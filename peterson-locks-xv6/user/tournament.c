#include "libtournament.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <sys/wait.h>  
#include "kernel/syscall.h"
#include "user/user.h"
#include "kernel/types.h"

int
main(int argc, char *argv[])
{
    int processes = 0;
    if (argv[1][0] == '2'){
        processes = 2;
    }
    if (argv[1][0] == '4'){
        processes = 4;
    }
    if (argv[1][0] == '8'){
        processes = 8;
    }
    if (argv[1][0] == '1' && argv[1][1] == '6'){
        processes = 16;
    }

    int tid = tournament_create(processes);
    if (tid < 0){
        printf("failed to create\n");
        return -1;
    }

    if(tournament_acquire() < 0){
        printf("failed to acquire\n");
        return -1;
    }

    printf("Tournament ID: %d, Process ID: %d\n", tid, getpid());

    if(tournament_release() < 0){
        printf("failed to release\n");
        return -1;
    }
    if(tid < processes -1){
        exit(0);
    }

    return 0;
}