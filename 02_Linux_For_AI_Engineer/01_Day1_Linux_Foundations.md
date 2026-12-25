# Day 1: Linux Foundations for AI Infrastructure

## Learning Objectives

By the end of Day 1, you should be able to:

- Explain the difference between Linux, the Linux kernel, and a Linux distribution.
- Describe how user space communicates with the kernel through system calls.
- Explain where C++ applications, shared libraries, and the kernel fit in the execution stack.
- Identify common Linux directories, distributions, CPU architecture, and kernel information.
- Inspect basic hardware and kernel information using Linux commands.

---

## 1. What Is Linux?

Linux is an open-source operating system kernel created around 1991. The kernel is the core software that controls hardware and provides services to applications.

Linux is often used to mean one of these things:

| Term | Meaning |
|---|---|
| Linux kernel | The core that manages processes, memory, filesystems, devices, and hardware |
| Linux distribution | The kernel plus system tools, libraries, package manager, and configuration |
| Linux server | A machine running a Linux distribution, usually for infrastructure or applications |

Common distributions include Ubuntu, Debian, Fedora, and RHEL. Ubuntu and Debian are commonly used for development and cloud workloads. Fedora is often used as a rapidly evolving desktop and server platform. RHEL is a commercially supported enterprise distribution.

---

## 2. Linux Architecture

```mermaid
flowchart TD
    A[C++ application] --> B[Standard C/C++ libraries]
    B --> C[glibc or libstdc++]
    C --> D[Linux system-call interface]
    D --> E[Linux kernel]
    E --> F[CPU, memory, storage, network, GPU]
```

### User space

User space contains applications and most supporting libraries. User-space code does not directly control hardware. It uses operating-system interfaces instead.

Examples include:

- The shell and command-line tools
- C++ applications
- Python applications
- glibc and libstdc++
- AI frameworks and their runtimes

### Kernel space

Kernel space contains the Linux kernel and its trusted kernel modules. It directly manages hardware and security-sensitive resources.

The kernel is responsible for:

- Process creation and scheduling
- Memory allocation and virtual memory
- Filesystem operations
- Device drivers
- Networking
- Permission and resource enforcement
- Communication with hardware

An application is not allowed to access protected kernel memory or hardware directly. It requests access through a controlled interface.

---

## 3. Linux Kernel vs Operating System

The kernel is only one part of a complete Linux system.

An operating system distribution also provides:

- GNU and other user-space utilities
- The shell
- Shared libraries
- Package repositories and package managers
- System services
- Configuration files
- Device management
- A default graphical or server environment

For example:

```text
Ubuntu distribution
├── Linux kernel
├── Ubuntu package repositories
├── apt package manager
├── GNU utilities
├── glibc
└── systemd and configuration
```

---

## 4. System Calls

A system call is a controlled request from user-space software to the Linux kernel.

For example, a C++ program can call `open()`, `read()`, or `write()` through library functions. These library calls eventually use system calls when kernel services are required.

```mermaid
sequenceDiagram
    participant App as C++ Application
    participant Lib as glibc / libstdc++
    participant Kernel as Linux Kernel
    participant HW as Hardware

    App->>Lib: Call file or network function
    Lib->>Kernel: Invoke system call
    Kernel->>HW: Read or write device
    HW-->>Kernel: Return result
    Kernel-->>Lib: Return status
    Lib-->>App: Return value or exception
```

If a C++ program performs a computation entirely in CPU registers and memory, it may not need a system call immediately. Once it opens a file, allocates memory, creates a process, or communicates over a network, it relies on kernel-provided services.

---

## 5. Processes and Memory

### Processes

A process is a running instance of a program. The kernel creates processes, assigns resources, schedules CPU execution, and isolates their memory.

Important process concepts:

- A process has a process ID, or PID.
- A process has virtual memory and other execution resources.
- Threads can share process resources while performing separate tasks.
- Containers add further isolation using kernel features.

### Memory

The kernel manages physical memory and virtual memory. Applications generally use virtual addresses rather than physical RAM addresses.

Common memory-related responsibilities include:

- Allocation and deallocation
- Page tables and address translation
- Page caching
- Swap management
- Memory protection

---

## 6. Filesystems and Devices

The kernel also manages:

- Filesystem operations
- Mount points
- Permissions
- Inodes and directory entries
- Block and character devices
- Network interfaces
- GPU and accelerator drivers

The Linux filesystem is organized under one root directory: `/`.

Important directories include:

| Directory | Purpose |
|---|---|
| `/` | Root of the filesystem |
| `/home` | Regular users' home directories |
| `/root` | Root user's home directory |
| `/etc` | System configuration |
| `/var` | Variable data such as logs and caches |
| `/tmp` | Temporary files |
| `/usr` | Most system programs and libraries |
| `/usr/local` | Locally installed software |
| `/dev` | Device interfaces |
| `/proc` | Live process and kernel information |
| `/sys` | Kernel and device information |
| `/mnt` | Temporary mount points |
| `/media` | Removable media mount points |

---

## 7. The Linux Boot Process

A typical Linux boot sequence is:

1. Firmware starts the machine using BIOS or UEFI.
2. The firmware loads the bootloader.
3. The bootloader loads the Linux kernel and initial RAM filesystem.
4. The kernel initializes CPU, memory, devices, and drivers.
5. The kernel starts the initial userspace process.
6. systemd starts and manages configured services.

### systemd

systemd is the service manager used by many Linux distributions. It starts system services, manages dependencies, starts targets, and handles system and service states.

It is not the kernel. It runs in user space and communicates with kernel-managed resources and services.

---

## 8. `/proc` and `/sys`

`/proc` is a virtual filesystem that exposes process and kernel information. Its contents are generated dynamically rather than stored as ordinary files on a disk.

Useful examples include:

- `/proc/cpuinfo`: CPU details
- `/proc/meminfo`: Memory details
- `/proc/<PID>`: Information about one process
- `/proc/self`: Information about the current process

`/sys` is a virtual filesystem that exposes kernel objects and device configuration. It is primarily used for hardware, kernel, and driver information.

---

## 9. Environment Variables

Environment variables are key-value settings inherited by processes.

Examples include:

- `PATH`: directories searched for executable commands
- `HOME`: the user's home directory
- `USER`: the current username
- `LANG`: locale settings
- `LD_LIBRARY_PATH`: additional directories searched for shared libraries

Check environment variables with:

```bash
echo "$PATH"
echo "$HOME"
env
```

---

## 10. Shared Libraries and C++ Applications

Linux shared libraries normally use the `.so` extension. Windows uses DLL files for dynamically linked libraries.

Common Linux C++ libraries include:

- `glibc`: C standard library and system-call interface
- `libstdc++`: C++ standard library
- Vendor or framework libraries: for example, GPU runtimes and AI libraries

When a dynamically linked C++ executable runs, the loader maps required shared libraries into its process. The C++ code, standard library, framework library, kernel interface, and kernel can therefore occupy separate but connected parts of the execution stack.

---

## 11. Linux in AI Infrastructure

Linux dominates servers and AI infrastructure because it provides:

- Strong process and memory isolation
- Wide hardware and GPU driver support
- Native support for containers and orchestration
- Efficient remote administration
- Powerful networking and storage tools
- Stable, scriptable automation
- Broad cloud-platform support
- An open-source ecosystem for AI frameworks and tools

AI workloads run on Linux frequently because training and inference systems are commonly deployed on Linux servers, GPUs, containers, and cloud infrastructure.

---

## 12. Day 1 Practice

Run the following commands in Ubuntu or WSL2.

### Identify the distribution and kernel

```bash
cat /etc/os-release
uname -r
uname -m
```

`uname -r` prints the kernel release. `uname -m` prints the machine architecture, such as `x86_64`.

### Inspect CPU and memory

```bash
lscpu
free -h
cat /proc/cpuinfo
cat /proc/meminfo
```

### Explore kernel interfaces

```bash
ls /proc
ls /sys
```

### Create and run a C++ program

Create `hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello from Linux C++!" << '\n';
    return 0;
}
```

Compile and execute it:

```bash
g++ hello.cpp -o hello
./hello
ldd ./hello
```

`ldd` shows dynamically linked libraries used by the executable. On Linux, shared libraries usually have a `.so` suffix.

---

## 13. Practice Questions

1. Is Linux the kernel or the full distribution?
2. What is the difference between user space and kernel space?
3. What happens when a C++ application opens a file?
4. Why might a C++ application depend on `glibc` and `libstdc++`?
5. What does `/proc` represent?
6. Which command prints the kernel release?
7. Why is Linux commonly used for AI infrastructure?
8. What role does systemd play in a Linux system?

---

## 14. Key Takeaways

- Linux includes a kernel and a large ecosystem of user-space tools.
- Applications run in user space and request protected services through system calls.
- The kernel manages processes, memory, filesystems, devices, networking, and hardware.
- `/proc` and `/sys` expose live kernel and system information.
- C++ applications commonly depend on `libstdc++`, `glibc`, system libraries, and optionally AI frameworks or GPU libraries.
- Linux provides a stable foundation for AI workloads in development, cloud, container, and server environments.
