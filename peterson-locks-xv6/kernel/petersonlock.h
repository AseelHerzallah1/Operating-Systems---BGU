#include <sys/types.h>

struct petersonlock {
    uint created;       // Is the lock created?
    uint interested[2];
    uint barrier;
    // For debugging:
    //char *name;        // Name of lock.
    int id;           // Process holding lock
    //struct spinlock lk; // spinlock protecting this sleep lock

  };
  

  int peterson_create(void);
  int peterson_acquire(int lock_id, int role);
  int peterson_release(int lock_id, int role);
  int peterson_destroy(int lock_id);

  