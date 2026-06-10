//#include <stdio.h>
#include "user/user.h"
#include "kernel/types.h"
#include "kernel/stat.h"

int peterson_create(void);
int peterson_acquire(int, int);
int peterson_release(int, int);
int peterson_destroy(int);


int
main(int argc, char *argv[])
{
    int lock_id = peterson_create();
    if (lock_id < 0) {
    printf("Failed to create lock\n");
    exit(1);
    }
    int fork_ret = fork();
    int role = fork_ret > 0 ? 0 : 1;
    //printf("PID %d assigned role %d\n", getpid(), role);
    for (int i = 0; i < 100; i++) {
        if (peterson_acquire(lock_id, role) < 0) {
            printf("Failed to acquire lock\n");
            exit(1);
        }
        //printf("%d\n", role);
        // Critical section
        if (role == 0)
            printf("Parent process in critical section\n");
        else
            printf("Child process in critical section\n");
        if (peterson_release(lock_id, role) < 0) {
            printf("Failed to release lock\n");
            exit(1);
        }
    }
    if (fork_ret > 0) {
        wait(0);
        printf("Parent process destroying lock\n");
        if (peterson_destroy(lock_id) < 0) {
            printf("Failed to destroy lock\n");
            exit(1);
        }
    }
    exit(0);
}