# Operating Systems Projects – Ben-Gurion University  

This repository contains my programming assignments for the **Operating Systems** course at BGU.  
All assignments are based on the **xv6-riscv** teaching OS and focus on core OS topics such as processes, scheduling, synchronization, memory management, and interprocess communication.  

---

## 📌 Assignments  

### 1️⃣ Processes and Scheduling (xv6)  
**General Description:**  
Introduces system calls, process management, and scheduling in xv6. Tasks include writing user programs, implementing new system calls, handling exit messages, and extending process creation to support multiple children.  

**Key Features:**  
- Implemented new system calls (`memsize`, exit with messages, `forkn`, `waitall`).  
- Added user programs for testing process creation and memory usage.  
- Extended process lifecycle handling with exit message support.  
- Distributed computation with multi-process array summation.  

**Technologies:**  
`C` · `xv6-riscv` · `QEMU` · `System Calls` · `Process Scheduling`  

---

### 2️⃣ Synchronization Mechanisms (xv6)  
**General Description:**  
Focuses on **process synchronization** by implementing Peterson locks and a Tournament Tree. Built both kernel-level and userspace synchronization primitives to enforce mutual exclusion across processes.  

**Key Features:**  
- Implemented Peterson’s lock with system calls (`create`, `acquire`, `release`, `destroy`).  
- Built a **Tournament Tree synchronization system** supporting up to 16 processes.  
- Library (`libtournament.c`) provides clean API for creating/acquiring/releasing locks.  
- Demonstrated correctness using synchronized multi-process programs.  

**Technologies:**  
`C` · `xv6-riscv` · `Peterson Locks` · `Concurrency` · `Tournament Tree`  

---

### 3️⃣ Memory Management & Shared Logging (xv6)  
**General Description:**  
Extends xv6’s virtual memory to support **shared memory** between processes and builds a **multi-process logging system** on top of it. Emphasizes paging, shared mappings, and atomic operations.  

**Key Features:**  
- Implemented `map_shared_pages` and `unmap_shared_pages` system calls.  
- Shared memory segments accessible across parent/child processes.  
- Built a multi-process logging system using a shared buffer.  
- Applied atomic operations (`__sync_val_compare_and_swap`) for safe concurrent writes.  
- Logging system supports multiple child writers with indexed messages.  

**Technologies:**  
`C` · `xv6-riscv` · `Virtual Memory` · `Shared Memory` · `Atomic Operations`  

---

## 🎯 Focus  

These projects provide **hands-on experience in OS development** with xv6, covering processes, scheduling, synchronization, and memory management — bridging theory with practical systems programming.  
