#include "user/user.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include <math.h>
#include "libtournament.h"

int *locks; 
int tid;
int lockIndex[4];
int role[4];
int L;


int tournament_create(int processes){
    //check if the number is invalid
    if (processes != 2 && processes != 4 && processes != 8 && processes != 16){
        printf("invalid number of processes: %d\n", processes);
        return -1;
    }

    // calculates the number of levels for each number of processes
    L = 1;
    if(processes == 4){
        L = 2;
    }
    if(processes == 8){
        L = 3;
    }
    if(processes == 16){
        L = 4;
    }
    

    // creating all the prterson locks
    locks =(int *) malloc(sizeof(int) * 15);
    for(int i = 0; i < processes - 1; i++){
        locks[i] = peterson_create();
        if (locks[i] < 0){
            printf("peterson create failed\n");
            free(locks);
            return -1;
        }
    }
    
    // forking N -1 processes
    for(int index = 0; index < processes -1; index++){
        int pid = fork();
        if(pid < 0){
            printf("fork failed\n");
            return -1;
        }
        if(pid == 0){
            tid = index;
            // assign each process a lock and a role in each tree level
            for(int l = 0; l < L; l++){
                role[l] =  (index&(1<<(L-l-1)))>>(L-l-1);
                lockIndex[l] = index >> (L-l);
            }
            return tid;
        }

    }
    // the last proccess is the parent
    tid = processes - 1;
    int index = tid;
    for(int l = 0; l < L; l++){
        role[l] =  (index&(1<<(L-l-1)))>>(L-l-1);
        lockIndex[l] = index >> (L-l);
    }
    return tid;
}

int tournament_acquire(void){
    for(int l = L -1; l >= 0; l--){
        int i = lockIndex[l] + (1 << l) - 1;
        if(peterson_acquire(locks[i], role[l]) < 0){
            return -1;
        }
    }
    return 0;
}

int tournament_release(void){
    for(int l = 0; l < L; l++){
        int i = lockIndex[l] + (1 << l) - 1;
        if(peterson_release(locks[i], role[l]) < 0){
            return -1;
        }
    }

    return 0;
}
