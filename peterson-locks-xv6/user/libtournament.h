

extern int *locks;
extern int tid;
extern int lockIndex[4];
extern int role[4];
extern int L;

int tournament_create(int processes);
int tournament_acquire(void);
int tournament_release(void);