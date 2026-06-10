#include "petersonlock.h"

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"
//check


struct petersonlock locksArray[15];
//int nextID = 0;
struct spinlock id_lock;
int initialize = 0;

int peterson_create(void){
    if(initialize == 0){
        initlock(&id_lock, "nextID");
        initialize = 1;
    }
    
    acquire(&id_lock);
    for(int i = 0; i < 15; i++){
        if(locksArray[i].created != 1){
            locksArray[i].created = 1;
            locksArray[i].id = i;
            locksArray[i].interested[0] = 0;
            locksArray[i].interested[1] = 0;
            locksArray[i].barrier = 0;
            //nextID++;
            release(&id_lock);
            return locksArray[i].id;
        }
    }
    return -1;

}

int peterson_acquire(int lock_id, int role){
    //check if the lock id is invalid
    // if (lock_id >= nextID){ 
    //     return -1;
    // }
    //check if the role is invalid
    //printf(" role = %d\n", role);
    if(role < 0 || role > 1){ 
        return -1;
    }
    // int index = -1;
    // for(int i = 0; i < 15; i++){
    //     if(locksArray[i].id == lock_id){
    //         index = i;
    //         break;
    //     }
    // }
    // //check if the lock id does not exist
    // if(index == -1){
    //     return -1;
    // }
    int index = lock_id;
    if(locksArray[index].created == 0){
        return -1;
    }
    int otherRole = 1 - role;
    __sync_lock_test_and_set(&locksArray[index].interested[role], 1);
    //printf("changed intersted role %d to 1\n", role);
    __sync_synchronize();
    //locksArray[index].interested[role] = 1;
    __sync_lock_test_and_set(&locksArray[index].barrier, role);
    //locksArray[index].barrier = role;
    __sync_synchronize();
    // int otherIsIntersted = locksArray[index].interested[otherRole];
    // int barrier = locksArray[index].barrier;
    while(locksArray[index].interested[otherRole] == 1 &&
        locksArray[index].barrier == role){
        yield();
        __sync_synchronize();
    }
    //printf("locksArray[index].interested[otherRole] =%d\n", locksArray[index].interested[otherRole] );
    return 0;

}

int peterson_release(int lock_id, int role){
    //check if the lock id is invalid
    // if (lock_id >= nextID){ 
    //     return -1;
    // }
    //check if the role is invalid
    if(role < 0 || role > 1){ 
        return -1;
    }
    // int index = -1;
    // for(int i = 0; i < 15; i++){
    //     if(locksArray[i].id == lock_id){
    //         index = i;
    //         break;
    //     }
    // }
    // //check if the lock id does not exist
    // if(index == -1){
    //     return -1;
    // }
    int index = lock_id;
    if(locksArray[index].created == 0){
        return -1;
    }
    __sync_synchronize();
    //locksArray[index].interested[role] = 0;
    __sync_lock_test_and_set(&locksArray[index].interested[role], 0);
    //__sync_lock_release(&locksArray[index].interested[role]);
    __sync_synchronize();
    return 0;
}
int peterson_destroy(int lock_id){
    //check if the lock id is invalid
    // if (lock_id >= nextID){ 
    //     return -1;
    // }
    // int index = -1;
    // for(int i = 0; i < 15; i++){
    //     if(locksArray[i].id == lock_id){
    //         index = i;
    //         break;
    //     }
    // }
    // //check if the lock id does not exist
    // if(index == -1){
    //     return -1;
    // }
    int index = lock_id;
    //check if the lock exists
    if(locksArray[index].created == 0){
        return -1;
    }
    //locksArray[index].created = 0;
    __sync_synchronize();
    __sync_lock_test_and_set(&locksArray[index].created, 0);
    //__sync_lock_release(&locksArray[index].created);
    return 0;
}