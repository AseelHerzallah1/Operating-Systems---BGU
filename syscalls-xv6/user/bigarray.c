#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int
main(int argc, char *argv[])
{
    //create the big array and initialize it 
    int *array = (int *)malloc(sizeof(int)* 1 << 16);
    for(int i = 0; i < 1 << 16; i++){
        array[i] = i;
    }

    int *pids = (int *)malloc(sizeof(int)*4);
    int pid = forkn(4, pids);
    // if we are in the parent process, call the waitall function and calculate the sum
    if(pid == 0){
        
        for(int i =0; i < 4; i++){
            printf("pid%d: %d\n",i, pids[i]);
        }
        int *n = (int *)malloc(sizeof(int));
        int *statuses = (int *)malloc(sizeof(int) * NPROC);
        if(waitall(n, statuses) == -1){
            printf("waitall failed");
            exit(0, "calculation has failed");
        }
        if(n[0] != 4){
            printf("number of finished children is not correct\n");
            exit(0, "calculation has failed");
        }
        int sum = statuses[0] + statuses[1] + statuses[2]+ statuses[3];
        printf("total sum is: %d\n", sum);
        exit(0, "calculation has completed");

    }
    else if(pid == -1){
        printf("forkn failed\n");
        exit(0, "calculation has failed");
    }
    //if we are on the child process, calculate the sum of the relative part
    else{
        int sum = 0;
        for(int i = (1 << 14)*(pid-1); i < (1 << 14)*pid; i++){
            if(1 << 16 > i)
                sum = sum + array[i];
        }
        printf("%d\n", sum);
        exit(sum, "");
    }
    exit(0, "");
}