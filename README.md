# xv6 Modifications

This repository contains modifications and enhancements to the [xv6](https://pdos.csail.mit.edu/6.828/2012/xv6.html) operating system, primarily focused on introducing new system calls and implementing advanced CPU scheduling algorithms.

## Features

### 1. New System Calls
The following system calls have been added to the xv6 kernel:

*   **`getreadcount` (SYS_getreadcount = 22)**: 
    *   **Description**: Returns the total number of bytes successfully read by the `read()` system call across all processes globally since the system booted.
    *   **Usage**: Useful for tracking global file system read activity.

*   **`set_priority` (SYS_set_priority = 23)**:
    *   **Description**: Allows a process to set its priority (nice value) between `-20` (highest priority) and `19` (lowest priority), similar to Linux.
    *   **Usage**: Used in conjunction with the Completely Fair Scheduler (CFS) to assign CPU time proportionally based on weights.

*   **`get_vruntime` (SYS_get_vruntime = 24)**:
    *   **Description**: Returns the virtual runtime (`vruntime`) of the currently executing process.
    *   **Usage**: Essential for profiling and debugging process execution under the CFS scheduler.

### 2. CPU Scheduling Algorithms
The default xv6 Round Robin scheduler has been extended to support multiple scheduling policies. The active scheduler can be selected at compile time using preprocessor directives (e.g., passing `SCHEDULER=FCFS` or `SCHEDULER=CFS` to `make`).

*   **First-Come, First-Served (FCFS)**:
    *   A non-preemptive scheduler that selects the runnable process with the earliest creation time.
    *   A `creation_time` field is added to the `proc` structure, uniquely assigned via a global counter when a process is allocated.

*   **Completely Fair Scheduler (CFS)**:
    *   A preemptive scheduler that models an ideal, precise multi-tasking CPU.
    *   Calculates a `weight` for each process based on its `nice` value using a pre-calculated mapping table.
    *   Tracks `vruntime` (virtual runtime). The scheduler always picks the runnable process with the lowest `vruntime`.
    *   Dynamically allocates a `time_slice` based on the target latency and the number of currently runnable processes.
    *   Child processes inherit a balanced `vruntime` from their parent or the minimum active `vruntime` to prevent unfair advantages.

*   **Round Robin (Default)**:
    *   The standard xv6 round-robin scheduler is retained as a fallback.

### 3. Printf Buffering Optimization
*   The user-space `printf` (`user/printf.c`) has been heavily modified to buffer output locally (`char out[512]`) before invoking the `write` system call. This significantly reduces the interleaving of console outputs when multiple processes print concurrently.

## Included Test Programs

Several user-space programs have been added to the `Makefile` to test these new features:
*   `readcount`: Tests the `getreadcount()` system call.
*   `cfstest`, `simplecfs`, `cfsadvanced`: Various test suites for verifying the correctness and fairness of the CFS scheduler.
*   `simpletest`: General test utility.

## How to Apply

If you have the standard xv6 source code, you can apply these modifications using the included patch file:

```bash
patch -p1 < xv6_modifications.patch
```

## Build Instructions

To build xv6 with a specific scheduler, use the `SCHEDULER` flag during `make`:

```bash
# Build with default Round Robin
make qemu

# Build with First-Come First-Served
make qemu SCHEDULER=FCFS

# Build with Completely Fair Scheduler
make qemu SCHEDULER=CFS
```
