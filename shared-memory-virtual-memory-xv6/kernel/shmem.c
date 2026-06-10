#include "types.h"
#define PTE_S (1L << 8) // shared page
#define PGSIZE 4096
// #include "vm.c"
// #include "proc.h"

uint64 map_shared_pages(struct proc* src_proc, struct proc* dst_proc, uint64 src_va, uint64 size){
    if(src_proc == 0 || dst_proc == 0){ //check if the proc is valid
        return 0;
    }
    acquire(&dst_proc->lock);
    acquire(&src_proc->lock);
    uint64 dstStart = PGROUNDUP(dst_proc->sz); // start mapping at the end of the dsr_proc virtual memmory  
    uint64 dstEnd =  PGROUNDUP(dstStart + size);
    uint64 srcStart = PGROUNDDOWN(src_va);
    uint64 offset = 0;
    for(uint64 dst_va = dstStart; dst_va < dstEnd; dst_va += PGSIZE){
        //find the address of the pte that corresponds to va in src_proc
        pte_t *pte = walk(src_proc->pagetable, srcStart + offset, 0); 
        // check if walk returns an valid pte and the requested mapping is valid and user accessible
        if(pte == 0 || (*pte & PTE_V) == 0 || (*pte & PTE_U) == 0){
            // if the pte wasn't valid, returns 0
            release(&src_proc->lock);
            release(&dst_proc->lock);
            return 0;
        }
        uint64 pa = PTE2PA(*pte); // find the pa of pte
        uint64 flags = *pte & 0x3FF;
        uint64 dst_flags = (flags & ~(PTE_R | PTE_W)) | PTE_R | PTE_W | PTE_S;
        // create new va in dst_proc 
        if(mappages(dst_proc->pagetable, dst_va, PGSIZE, pa, dst_flags) != 0){ 
            //if the mappages falied, returns 0 
            release(&src_proc->lock);
            release(&dst_proc->lock);

            return 0;
        }
        //dst_proc->sz = dst_va;
        offset += PGSIZE;
        
    }
    // update the dst_proc size
    dst_proc->sz = dstEnd;
    release(&src_proc->lock);
    release(&dst_proc->lock);
    // returns the virtual address in the dst_proc
    return dstStart + (src_va - srcStart);
}

uint64 unmap_shared_pages(struct proc* p, uint64 addr, uint64 size){
    if(p == 0){ //check if the proc is valid
        return -1;
    }
    uint64 start = PGROUNDDOWN(addr);
    uint64 end = PGROUNDUP(addr + size);
    acquire(&p->lock);
    for(uint64 a = start; a < end; a += PGSIZE){
        //find the address of the pte that corresponds to addr in the process
        pte_t *pte = walk(p->pagetable, a, 0); 
        //check if the address is invalid or the mapping is shared
        if(pte == 0 || (*pte & PTE_S) == 0){
            release(&p->lock);
            return -1;
        }
    }
    // unmap the shared memory
    uvmunmap(p->pagetable, start, (end-start)/PGSIZE, 0);
    // update the process size
    if(end == p->sz){
        p->sz = start;

    }
    release(&p->lock);
    return 0;
     
}
