// Shared ABI structures for U02 syscalls (meminfo and psinfo).
// Includable from both kernel/ and user/ after kernel/types.h.
// Error semantics: syscalls return -1 on null/invalid user pointer,
// non-positive max_procs, or copyout() failure; meminfo() returns 0
// on success and psinfo() returns the number of entries copied (>= 0).
#ifndef KERNEL_SYSINFO_H
#define KERNEL_SYSINFO_H

// Memory statistics returned by sys_meminfo().
struct meminfo {
  uint64 page_size;  // Page/frame size in bytes (PGSIZE)
  uint64 free_pages; // Number of free physical frames in kmem.freelist
  uint64 free_bytes; // Total free physical memory in bytes
  uint64 proc_sz;    // Virtual memory size of current process (p->sz)
};

// Per-process snapshot returned by sys_psinfo().
struct procinfo {
  int pid;           // Process ID
  int state;         // Process state (enum procstate)
  uint64 dispatches; // Times selected by scheduler()
  char name[16];     // Process name
};

// Optional extension (M6 / TSK-06.1): global syscall invocation counters.
#define NSYSCALLS 26

struct syscount_info {
  uint64 counts[NSYSCALLS]; // Invocations per syscall number (1..25)
  uint64 total;             // Total valid syscall invocations since boot
};

#endif
