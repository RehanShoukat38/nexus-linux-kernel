# ZENOVIX Linux
### Custom Linux Kernel | Operating Systems Project

<p align="center">
  <strong>Extending the Linux Kernel Through Custom System Calls and Memory Management</strong>
</p>

---

## Overview

**ZENOVIX Linux** is a customized Linux-based operating system developed to explore, modify, and extend the internal architecture of the Linux kernel.

The project focuses on kernel-level development by introducing custom system calls, process information interfaces, memory monitoring capabilities, and additional operating system functionality.

Built on the open-source Linux kernel, ZENOVIX demonstrates how kernel components can be customized, compiled, and integrated to provide enhanced system-level features.

The project emphasizes practical implementation of operating system concepts, including kernel-space programming, process management, virtual memory, and communication between user space and kernel space.

---

## Core Features

- Custom Linux kernel identity and version configuration.
- Group-specific kernel boot identification.
- Implementation of custom system calls.
- Kernel-space and user-space communication.
- Process information retrieval.
- Custom memory monitoring interface.
- Process-specific memory statistics.
- Virtual memory and page fault monitoring.
- Configurable memory usage threshold.
- Kernel-level memory warnings.
- Custom character device interface.
- Kernel compilation and integration.

---

## Project Modules

### Module 1 — Kernel Customization and System Calls

This module focuses on extending the Linux kernel through custom system calls and kernel-level modifications.

**Key Implementations:**

- Custom kernel version identification.
- Customized kernel boot banner.
- Custom system call for retrieving calling process information.
- Additional custom system call.
- Communication between kernel space and user space.
- User-space testing applications written in C.
- Kernel recompilation and integration.

**Technical Concepts:**

- Linux system call architecture.
- Kernel-space and user-space interaction.
- Process control structures.
- `copy_to_user()`.
- Kernel logging using `printk()`.
- Kernel configuration and compilation.
- Input validation and error handling.

### Module 2 — Process Scheduling

This module focuses on understanding and configuring Linux process scheduling mechanisms.

**Key Configuration:**

- Scheduling algorithm: Round Robin (`SCHED_RR`).
- Time slice: 100 milliseconds.

The scheduling component demonstrates process execution management and time-sharing concepts within the operating system.

### Module 3 — Memory Management

This module introduces a custom kernel-level memory monitoring interface using the Linux Proc filesystem.

**Key Implementations:**

- Custom `/proc/memstat_g5` interface.
- Total system memory monitoring.
- Available memory monitoring.
- Process-specific memory statistics.
- Virtual memory size (VSZ).
- Resident Set Size (RSS).
- Minor and major page fault statistics.
- Virtual Memory Area (VMA) monitoring.
- Configurable 64 MB memory threshold.
- Kernel warnings when monitored processes exceed the configured threshold.
- Memory allocation and testing utility.

**Technical Concepts:**

- Virtual memory management.
- Physical memory monitoring.
- Process address spaces.
- Page faults.
- Resident memory tracking.
- Linux Proc filesystem.
- Kernel memory structures.
- Loadable kernel modules.

---

## System Configuration

| Component | Configuration |
|---|---|
| Base Operating System | Ubuntu Linux |
| Kernel | Customized Linux Kernel |
| Kernel Suffix | `-G5-ZENOVIX` |
| Programming Language | C |
| Process Scheduling | `SCHED_RR` |
| Scheduling Time Slice | 100 ms |
| Memory Threshold | 64 MB |
| Memory Interface | `/proc/memstat_g5` |
| Character Device | `/dev/group5` |
| Device Buffer Size | 2048 bytes |

---

## System Architecture

```text
       User-Space Applications
                  |
                  v
    +---------------------------+
    |   Custom System Calls     |
    |   Proc Filesystem         |
    |   Device Interface        |
    +---------------------------+
                  |
                  v
    +---------------------------+
    |    ZENOVIX Linux Kernel    |
    +---------------------------+
                  |
          +-------+-------+
          |               |
          v               v
    Process Management  Memory Management
          |               |
          +-------+-------+
                  |
                  v
           Hardware Resources
```

---

## Testing and Verification

The following commands can be used to verify the customized kernel and its functionality.

**1. Verify the Running Kernel**

```bash
uname -r
```

**2. Inspect Kernel Boot Messages**

```bash
sudo dmesg | grep -i zenovix
```

**3. Access Memory Monitoring Interface**

```bash
sudo cat /proc/memstat_g5
```

**4. Select a Process for Memory Monitoring**

```bash
echo $$ | sudo tee /proc/memstat_g5
```

**5. Display Process Memory Statistics**

```bash
sudo cat /proc/memstat_g5
```

**6. Inspect Kernel Warnings**

```bash
sudo dmesg | tail -30
```

---

## Technologies and Tools

| Technology | Purpose |
|---|---|
| C | Kernel and system-level programming |
| Linux Kernel | Core operating system |
| GCC | C compilation |
| GNU Make | Kernel build automation |
| Proc Filesystem | Kernel-to-user-space information interface |
| Linux Kernel Modules | Extensible kernel functionality |
| Ubuntu | Development environment |
| VMware | Virtualized development platform |
| Git & GitHub | Version control and collaboration |

---

## Learning Objectives

This project provides practical experience in:

- Understanding Linux kernel architecture.
- Modifying and recompiling the Linux kernel.
- Implementing custom system calls.
- Understanding process scheduling mechanisms.
- Developing kernel-level memory monitoring interfaces.
- Analyzing virtual and physical memory usage.
- Understanding page faults and process address spaces.
- Working with kernel data structures.
- Debugging and testing kernel-level functionality.

---

## Development Environment

The project is developed and tested in a virtualized Ubuntu Linux environment using VMware.

Kernel modifications and supporting C programs are compiled and tested within the Linux environment.

---

## Academic Context

ZENOVIX Linux is an educational operating system project developed as part of an Operating Systems Laboratory course.

It demonstrates practical applications of Linux kernel customization, system call development, process scheduling, and memory management.

---

## License

Linux kernel-derived modifications are subject to the **GNU General Public License v2.0 (GPL-2.0)** and applicable licensing requirements.

---

<p align="center">
  <strong>ZENOVIX Linux</strong><br>
  <em>Exploring Operating Systems Beyond the User Interface — At the Kernel Level.</em>
</p>
