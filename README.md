<div align="center">

# 🐧 ZENOVIX Linux

### Custom Linux Kernel & Operating System Project

**Extending Linux Kernel Capabilities Through Custom System Calls and Memory Management**

<br>

![Linux](https://img.shields.io/badge/OS-Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c)
![Kernel](https://img.shields.io/badge/Kernel-Customized-1793D1?style=for-the-badge&logo=linux&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Ubuntu-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)
![License](https://img.shields.io/badge/License-GPL--2.0-blue?style=for-the-badge)

<br>

**Kernel Customization · System Calls · Process Management · Memory Monitoring**

---

</div>

## 📖 Table of Contents

- [Overview](#-overview)
- [Project Highlights](#-project-highlights)
- [System Configuration](#-system-configuration)
- [Project Modules](#-project-modules)
  - [Module 1: Kernel Customization & System Calls](#module-1--kernel-customization--system-calls)
  - [Module 3: Memory Management](#module-3--memory-management)
- [System Architecture](#-system-architecture)
- [Testing & Verification](#-testing--verification)
- [Technologies & Tools](#-technologies--tools)
- [Learning Outcomes](#-learning-outcomes)
- [Development Environment](#-development-environment)
- [License](#-license)

---

## 🔍 Overview

**ZENOVIX Linux** is a customized Linux-based operating system developed to explore, modify, and extend the internal architecture of the Linux kernel.

The project focuses on kernel-level development by introducing custom system calls, process information interfaces, memory monitoring capabilities, and additional operating system functionality.

Built upon the open-source Linux kernel, ZENOVIX demonstrates how existing kernel components can be customized, compiled, and integrated to introduce additional system-level functionality.

The project provides practical implementation of fundamental operating system concepts, including:

- Kernel-space and user-space communication.
- System call implementation.
- Process management and scheduling.
- Virtual memory management.
- Physical memory monitoring.
- Kernel-level debugging and recompilation.

---

## ⚡ Project Highlights

<table>
<tr>
<td width="50%">

### ⚙️ Kernel Customization

Custom kernel identity, version configuration, and boot identification.

</td>
<td width="50%">

### 🔗 Custom System Calls

Additional kernel interfaces for retrieving process-related information.

</td>
</tr>
<tr>
<td width="50%">

### 🧠 Memory Monitoring

Process-specific memory statistics through a custom Proc filesystem interface.

</td>
<td width="50%">

### 📊 Process Analysis

Monitoring virtual memory, resident pages, and page fault statistics.

</td>
</tr>
<tr>
<td width="50%">

### 🚀 Process Scheduling

Round Robin scheduling configuration with a 100 ms time slice.

</td>
<td width="50%">

### 🔧 Kernel Development

Kernel compilation, integration, debugging, and testing.

</td>
</tr>
</table>

---

## 🛠️ System Configuration

| Component | Configuration |
|:---|:---|
| Operating System | ZENOVIX Linux |
| Base Distribution | Ubuntu Linux |
| Kernel Suffix | `-G5-ZENOVIX` |
| Programming Language | C |
| Process Scheduling | `SCHED_RR` |
| Scheduling Time Slice | 100 ms |
| Memory Threshold | 64 MB |
| Memory Monitoring Interface | `/proc/memstat_g5` |
| Character Device | `/dev/group5` |
| Device Buffer Size | 2048 bytes |

---

## 📦 Project Modules

### Module 1 — Kernel Customization & System Calls

This module focuses on modifying and extending the existing Linux kernel through custom system calls and kernel-level configurations.

#### Key Features

- Custom kernel version and operating system identity.
- Group-specific kernel boot banner.
- Custom system call for retrieving calling process information.
- Additional group-specific system call.
- Communication between kernel space and user space.
- User-space system call testing through C programs.
- Kernel recompilation and integration.

#### Technical Concepts

| Concept | Description |
|:---|:---|
| System Calls | Interface between user applications and the kernel |
| Process Structures | Accessing kernel-level process information |
| `copy_to_user()` | Transferring information to user space |
| `printk()` | Kernel logging and debugging |
| Kernel Configuration | Configuring and building the Linux kernel |
| Error Handling | Input validation and safe system call execution |

---

### Module 3 — Memory Management

This module implements a custom kernel-level memory monitoring interface using the Linux Proc filesystem.

It provides system-wide and process-specific memory information to help analyze memory consumption and virtual memory behavior.

#### Key Features

- Custom `/proc/memstat_g5` interface.
- Total system memory monitoring.
- Available memory monitoring.
- Process-specific memory statistics.
- Virtual Memory Size (VSZ).
- Resident Set Size (RSS).
- Minor and major page fault statistics.
- Virtual Memory Area (VMA) monitoring.
- Configurable 64 MB memory threshold.
- Kernel warnings when monitored processes exceed the configured threshold.
- Memory allocation and testing utility.

#### Memory Monitoring Parameters

| Parameter | Description |
|:---|:---|
| Total Memory | Total available physical memory |
| Free Memory | Currently available free memory |
| VSZ | Total virtual memory allocated to a process |
| RSS | Physical memory currently occupied by a process |
| Minor Faults | Page faults resolved without disk I/O |
| Major Faults | Page faults requiring disk I/O |
| VMA | Virtual memory regions associated with a process |

#### Memory Monitoring Interface

The custom Proc filesystem interface provides a way to inspect memory statistics from user space.

```bash
/proc/memstat_g5
```

The interface supports selecting a process for monitoring and displaying its memory-related information.

---

## 🏗️ System Architecture

ZENOVIX follows a layered architecture connecting user-space applications with custom kernel interfaces and underlying hardware resources.

```text
              USER SPACE
                   |
        +----------------------+
        |  User Applications   |
        |  C Testing Programs  |
        +----------------------+
                   |
                   v
           KERNEL INTERFACES
                   |
        +----------------------+
        |   Custom System      |
        |       Calls          |
        |                      |
        |   Proc Filesystem    |
        |                      |
        |   Character Device   |
        +----------------------+
                   |
                   v
              ZENOVIX
             LINUX KERNEL
                   |
        +----------------------+
        |  Process Management  |
        |                      |
        |  Memory Management   |
        |                      |
        |  Scheduling          |
        +----------------------+
                   |
                   v
           HARDWARE RESOURCES
```

---

## 🧪 Testing & Verification

The following commands can be used to verify the customized kernel and memory monitoring functionality.

#### 1. Verify Running Kernel

```bash
uname -r
```

#### 2. Inspect Kernel Boot Messages

```bash
sudo dmesg | grep -i zenovix
```

#### 3. Access Memory Monitoring Interface

```bash
sudo cat /proc/memstat_g5
```

#### 4. Select a Process for Monitoring

```bash
echo $$ | sudo tee /proc/memstat_g5
```

#### 5. Display Process Memory Statistics

```bash
sudo cat /proc/memstat_g5
```

#### 6. Inspect Kernel Warnings

```bash
sudo dmesg | tail -30
```

---

## 💻 Technologies & Tools

<div align="center">

![C](https://img.shields.io/badge/C-Programming-00599C?style=flat-square&logo=c)
![Linux](https://img.shields.io/badge/Linux-Kernel-FCC624?style=flat-square&logo=linux)
![Ubuntu](https://img.shields.io/badge/Ubuntu-Development-E95420?style=flat-square&logo=ubuntu)
![GCC](https://img.shields.io/badge/GCC-Compiler-437291?style=flat-square&logo=gnu)
![Git](https://img.shields.io/badge/Git-Version_Control-F05032?style=flat-square&logo=git)
![GitHub](https://img.shields.io/badge/GitHub-Repository-181717?style=flat-square&logo=github)

</div>

| Technology | Purpose |
|:---|:---|
| C Programming | Kernel and system-level programming |
| Linux Kernel | Core operating system |
| GCC | C compilation |
| GNU Make | Kernel build automation |
| Proc Filesystem | Kernel-to-user-space information interface |
| Linux Kernel Modules | Extensible kernel functionality |
| Ubuntu | Development environment |
| VMware | Virtualized development platform |
| Git & GitHub | Version control and collaboration |

---

## 🎯 Learning Outcomes

Through this project, the following operating system concepts are explored:

- Understanding the internal architecture of Linux.
- Modifying and recompiling the Linux kernel.
- Implementing custom system calls.
- Understanding kernel-space and user-space communication.
- Exploring process scheduling mechanisms.
- Developing kernel-level memory monitoring interfaces.
- Analyzing process memory consumption.
- Understanding virtual memory and page faults.
- Working with Linux kernel data structures.
- Practicing kernel debugging and testing.

---

## 🖥️ Development Environment

The project is developed within an Ubuntu Linux environment running on VMware.

Kernel modifications, C programs, compilation, and testing are performed directly within the virtualized Linux environment.

---

## 📜 License

Linux kernel-derived modifications are subject to the **GNU General Public License v2.0 (GPL-2.0)** and applicable licensing requirements.

---

<div align="center">

# 🐧 ZENOVIX Linux

### Beyond the User Interface. Inside the Kernel.

**Exploring · Customizing · Extending Linux**

<br>

*An Operating Systems Laboratory Project*

</div>
