#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h" 
//#include <stdint.h>
//#include <stdio.h>
#define PGSIZE 4096

int
main(int argc, char *argv[])
{
    // parent create buffer to be shared
    char *buffer = malloc(PGSIZE); 
    memset(buffer, 0, PGSIZE); // reinitialized the buffer values to 0
    ushort childInd = 0;
    uint64 addr = 0;
    int parentPid = getpid();
    // fork 4 child process
    for(int i = 1; i < 5; i++){
        int pid = fork();
        if(pid == 0){
            childInd = i;
            // for each child, map the shared buffer
            addr = sys_map_shared_pages(parentPid,(uint64) buffer, PGSIZE);
            if(addr == 0){
                printf("map failed\n");
            }
        
            break;
        }
    }

    // for each child implement header writes
    if(childInd > 0){
        char *currAddr = (char *) addr;
        char msg[52];
        for(int i = 0; i < 29; i++){
            msg[i] = '0' + (childInd);
        }
        msg[29] = '\0';
        ushort length = 30;
        // create the new header the child want to write
        uint newHeader =  ((uint)childInd << 16) | length; 
        // check if we havent reached the end of the buffer
        while(currAddr + 4 + length < (char *) addr + PGSIZE){
            uint *header = (uint *)currAddr;
            // atomic header writes - if the current header is 0, the child can write the new header and message
            if(__sync_val_compare_and_swap(header, 0, newHeader) == 0){
                // write the message to the buffer after the header
                memcpy(currAddr + 4, msg, length);
                // the first 3 children only write once and the forth continues untill the end of the buffer
                if(childInd < 4){
                    break;
                }

            }
            // if the header wasn't 0, the header is not available- so the child countinues to the next
            else{
                uint currentHeader = *header;
                if(currentHeader != 0) {
                    ushort currentLength = currentHeader & 0xFFFF;
                    currAddr += 4 + currentLength;
                } else {
                    currAddr += 4;
                }
            }
            // align the next 4-byte boundary
            currAddr = (char *)(((uint64)currAddr + 3) & ~3);
        }
        exit(0);
    }
    
    //the parent waits for the children to finish
    for(int i = 0; i < 4; i++){
        wait(0);
    }
    // the parent run through the shared buffer
    int offset = 0;
    while(offset < PGSIZE){
        uint *header = (uint *)(buffer + offset);
        // if the header is not 0, reads the message from the child
        if(*header != 0){
            ushort childIndex = (*header) >> 16;
            ushort length = (*header) & 0xFFFF;
            // check if the header is valid
            if (childIndex > 4 || length > 100 || length == 0) {
                printf("Invalid header at offset %d: 0x%x (child=%d, len=%d)\n", 
                       offset, *header, childIndex, length);
                break;
            }
            // print the message 
            printf("childInd: %d, message length: %d\n", childIndex, length);
            char *msg = (char *)(header + 1); 
            for(int i = 0; i < length && i < 50; i++) {
                printf("%c", msg[i]);
            }
            printf("\n");
            offset += 4 + length;
        }
        else{
            offset += 4;
        }
        //align the next 4-byte boundary
        offset = (offset + 3) & ~3;
    }

    return 0;
}

