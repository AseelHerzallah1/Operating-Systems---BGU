#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h" 


int
main(int argc, char *argv[])
{
    int flag = 0;
    if(argc > 1 && strcmp(argv[1],"flag") == 0){
        flag = 1;
    }

    int parentPid = getpid();
    //create shared memory buffer
    char *mem = malloc(4096);
    // fork a child
    int pid = fork();
    // the parent prints the message form the child at the memory buffer
    if(pid != 0){
        sleep(10); //wait for the child to write to mem
        printf(mem);
       
    }
    else{
        printf("Size before mapping: %p\n", sbrk(0));
        // the child calls the map function to map the memory from the parent to the child
        uint64 childAddr = sys_map_shared_pages(parentPid, (uint64)mem, sizeof("Hello daddy\n")+1);
        if(childAddr == 0){
            printf("map failed\n");
            exit(1);
        }
        // the child writes to the shared memory
        memcpy((void*)childAddr, "Hello daddy\n", strlen("Hello daddy\n") + 1);
        printf("Size after mapping: %p\n", sbrk(0));
        // if the flag wasn't raised, unmap the shared pages
        if(flag == 0){
            if(sys_unmap_shared_pages(getpid(), childAddr, sizeof("Hello daddy\n")+1) == -1){
                printf("unmap failed\n");
            }
            printf("Size after unmapping: %p\n", sbrk(0));
        }
        
        // allocate new memory in the child process
        char *newMal = malloc(4096*100);
        if(newMal == 0){
            printf("malloc failed\n");
        }
        printf("Size after malloc: %p\n", sbrk(0));
        free(newMal);
        exit(0);
        
    }
    wait(0);
    return 0;
    
}


