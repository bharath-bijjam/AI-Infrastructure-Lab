# Day 1: Linux Foundations for AI Infrastructure

## Learning Objectives

By the end of this lesson, you should be able to:

- Distinguish Linux, the Linux kernel, a Linux distribution, and a Linux host.
- Explain how applications move from user space to kernel space.
- Describe processes, threads, virtual memory, filesystems, devices, and system calls.
- Navigate, inspect, and manage a Linux system from the command line.
- Interpret common CPU, memory, storage, network, kernel, and GPU information.
- Understand how Linux supports containers, cloud instances, and AI workloads.
- Use basic shell commands safely and troubleshoot common environment issues.

---

## 1. What Is Linux?

Linux is an open-source operating system kernel created by Linus Torvalds in 1991. The kernel is the low-level software that manages the computer's hardware and provides services to applications.

People use "Linux" to describe several related concepts:

| Term | Meaning | Example |
|---|---|---|
| Linux kernel | Core process, memory, filesystem, networking, and device-management software | `5.15.0-...` |
| Linux distribution | Kernel plus package manager, GNU tools, libraries, services, and configuration | Ubuntu, Debian, Fedora, RHEL |
| Linux host | A physical or virtual machine running a Linux distribution | AI workstation, VM, cloud instance |
| Linux environment | A shell or runtime environment on a Linux host | Terminal, SSH session, container |

Common distributions include:

- **Ubuntu:** Popular for development, servers, containers, and cloud images.
- **Debian:** Known for stability and a large package ecosystem.
- **Fedora:** Frequently used as an upstream and rapid-development platform.
- **RHEL and Rocky Linux:** Common in supported enterprise environments.
- **Amazon Linux:** A Linux distribution commonly used on AWS instances.
- **WSL distributions:** Linux environments that run inside Windows using WSL.

Check the current distribution and kernel:

```bash
cat /etc/os-release
uname -a
uname -r
uname -m
```

- `uname -r` prints the kernel release.
- `uname -m` prints the machine architecture, such as `x86_64` or `aarch64`.
- `uname -a` prints combined kernel, hostname, architecture, and build information.

---

## 2. Linux Architecture

```mermaid
flowchart TD
    A[Shell or C++ / Python / AI application]
    B[GNU utilities, runtimes, and shared libraries]
    C[glibc / libstdc++ / framework libraries]
    D[Linux system-call interface]
    E[Linux kernel]
    F[CPU, memory, storage, network, GPU]

    A --> B
    B --> C
    C --> D
    D --> E
    E --> F
```

### 2.1 User space

User space includes applications and most supporting software. It is where the shell, command-line tools, Python interpreters, C++ programs, databases, AI frameworks, and containers run.

User-space code cannot access protected kernel memory or hardware directly. It requests services through the kernel's application programming interface (API), mainly system calls.

Common user-space components include:

- Bash or another shell
- GNU core utilities such as `ls`, `cp`, and `grep`
- Shared libraries such as `glibc` and `libstdc++`
- Package managers such as `apt`, `dnf`, or `yum`
- Service managers such as `systemd`
- Language runtimes and AI frameworks

### 2.2 Kernel space

The kernel runs in a privileged area of memory and is responsible for shared system resources.

Its major responsibilities include:

- Creating and scheduling processes
- Managing virtual and physical memory
- Handling interrupts and hardware devices
- Reading and writing filesystems
- Enforcing permissions and security policies
- Managing network connections
- Providing CPU, GPU, storage, and accelerator drivers
- Supporting container isolation and namespaces

An application cannot ordinarily switch to kernel mode or access another process's memory. It makes a controlled request and the kernel validates the request and performs the operation.

---

## 3. Linux Kernel and Distribution

The kernel is only one component of a usable Linux system.

```text
Ubuntu distribution
├── Linux kernel
├── apt package manager
├── Ubuntu package repositories
├── GNU utilities
├── glibc
├── Bash
├── systemd
├── Device management
└── System configuration
```

This separation allows the same kernel design to be packaged for different purposes:

- A server distribution can minimize graphical software.
- A desktop distribution can include a graphical environment.
- A cloud image can include a minimal agent and cloud-init.
- A container image can contain only an application and its required libraries.

The kernel and distribution are upgraded and managed differently. For example, a package update may update `systemd` or `glibc`, while a kernel update changes the kernel image and may require a reboot.

---

## 4. System Calls

A system call is a controlled request from user-space software to the Linux kernel. System calls are the boundary between applications and kernel services.

Examples include:

| System call | Purpose |
|---|---|
| `open()` / `close()` | Open or close a file |
| `read()` / `write()` | Read or write data |
| `fork()` / `execve()` | Create and execute processes |
| `mmap()` | Map memory into a process |
| `socket()` / `connect()` | Create and connect network sockets |
| `ioctl()` | Send a device-specific request |

In C++, `open()`, `read()`, `write()`, and similar calls are usually reached through library APIs rather than called directly.

```mermaid
sequenceDiagram
    participant App as C++ / Python Application
    participant Lib as glibc / Runtime
    participant Sys as System-call Interface
    participant Kernel as Linux Kernel
    participant HW as Device or Memory

    App->>Lib: Request file or network operation
    Lib->>Sys: Invoke system call
    Sys->>Kernel: Enter kernel mode
    Kernel->>HW: Perform protected operation
    HW-->>Kernel: Return result
    Kernel-->>App: Return status or error
```

If a C++ program performs a calculation entirely in registers and memory, it may not perform a system call immediately. Once it opens a file, allocates memory, creates a process, or communicates over a network, it relies on kernel-provided services.

Inspect system calls made by a command:

```bash
strace -c ls
strace -e openat,read,write ls
```

`strace` may not be installed by default. On Ubuntu:

```bash
sudo apt update
sudo apt install strace
```

---

## 5. Processes, Threads, and Scheduling

### 5.1 Processes

A process is a running instance of a program. The kernel gives every process a process ID (PID), virtual memory, open file descriptors, environment variables, and scheduling information.

Important process concepts:

- A process has a unique PID.
- A parent process can create child processes.
- A thread is an execution path inside a process.
- Threads in one process share memory and resources.
- Separate processes usually have separate virtual address spaces.
- Containers add namespace and control-group isolation.

Inspect processes:

```bash
ps aux
ps -ef
top
htop
pidof python3
```

Stop a process safely:

```bash
kill <PID>
kill -TERM <PID>
kill -KILL <PID>
```

`kill -TERM` asks the process to stop gracefully. `kill -KILL` forcibly terminates it and should be used only when a process does not stop cleanly.

### 5.2 CPU scheduling

The scheduler decides which runnable process or thread receives CPU time. CPU-heavy AI and numerical workloads benefit from:

- Adequate CPU cores
- NUMA awareness
- CPU affinity
- Low contention from other processes
- GPU acceleration for supported operations

View CPU utilization and load:

```bash
uptime
top
lscpu
```

The load average represents demand for runnable or uninterruptible tasks over 1, 5, and 15 minutes. It is not simply CPU usage; it can include tasks waiting on I/O.

### 5.3 Foreground and background jobs

```bash
sleep 30 &
jobs
fg %1
# Press Ctrl+Z to suspend
bg %1
```

`&` starts a command in the background. `jobs` lists jobs in the current shell. `fg` restores a job to the foreground, and `bg` resumes a suspended job.

---

## 6. Memory and Virtual Memory

The kernel manages physical memory and virtual memory. Applications generally use virtual addresses rather than physical RAM addresses.

Virtual memory provides:

- Isolation between processes
- Page tables and address translation
- Memory protection
- Demand paging
- Page caching
- Swap or page-out support
- Shared memory mappings

Check memory:

```bash
free -h
cat /proc/meminfo
vmstat 1
```

Important `free -h` fields include:

- **total:** Physical RAM available to the system.
- **used:** RAM used by applications and kernel structures.
- **free:** Completely unused RAM.
- **buff/cache:** RAM used for reclaimable kernel caches.
- **available:** Estimate of RAM available for new applications.

For memory troubleshooting, `available` is usually more useful than `free`. Linux caches data to improve performance and can reclaim that cache when applications need memory.

Swap is disk-backed virtual memory. Excessive swap use can reduce performance because disk access is much slower than RAM access.

```bash
swapon --show
cat /proc/swaps
```

---

## 7. Filesystems and Directory Layout

Linux exposes its filesystem under one root directory: `/`. A filesystem has a unified hierarchy even when data is stored on multiple disks or remote systems.

Important directories include:

| Directory | Purpose |
|---|---|
| `/` | Root of the filesystem hierarchy |
| `/bin` | Essential user commands |
| `/sbin` | Essential system administration commands |
| `/home` | Regular users' home directories |
| `/root` | Root user's home directory |
| `/etc` | System and application configuration |
| `/var` | Logs, caches, spools, and other variable data |
| `/tmp` | Temporary files |
| `/usr` | System programs and read-only shared data |
| `/usr/local` | Locally installed software |
| `/opt` | Optional or vendor software |
| `/dev` | Device interfaces |
| `/proc` | Dynamic process and kernel information |
| `/sys` | Kernel objects and device configuration |
| `/run` | Runtime state since the latest boot |
| `/mnt` | Temporary mount points |
| `/media` | Removable media mount points |
| `/srv` | Data for services |

### 7.1 Files and permissions

Linux permissions are applied to:

- The file owner
- The file's group
- Other users

```bash
ls -l
touch example.txt
chmod 640 example.txt
chown $USER:$USER example.txt
```

The permission string `-rw-r-----` means:

- `-`: regular file
- `rw-`: owner can read and write
- `r--`: group can read
- `---`: others have no permissions

Files and directories use different execute semantics. For a directory, execute permission allows a user to enter or access names inside it:

```bash
chmod 750 scripts
ls -ld scripts
```

Use `sudo` only for commands that require elevated privileges:

```bash
sudo apt update
sudo systemctl status ssh
```

Avoid running an AI application, package manager script, or shell command as root unless required.

### 7.2 Links

```bash
ln file.txt hard-link.txt
ln -s file.txt symbolic-link.txt
```

- A hard link points to the same inode as another name.
- A symbolic link stores a path to the target.
- Symbolic links can cross filesystems; hard links cannot generally link across separate filesystems.

### 7.3 Mounts and storage

```bash
df -h
df -i
du -sh *
lsblk
mount
findmnt
```

- `df -h` checks filesystem capacity.
- `df -i` checks inode capacity.
- `du -sh` estimates directory disk usage.
- `lsblk` lists block devices and mount relationships.
- `findmnt` presents an organized mount table.

A filesystem can report free disk space but still fail to create a file if it has exhausted inodes.

---

## 8. The Shell and Command-Line Basics

The shell is a command interpreter and scripting environment. Bash is commonly used on Linux.

### 8.1 Navigation and file operations

```bash
pwd
ls -lah
cd /var/log
cd ~
mkdir -p project/data
cp -a source destination
mv old.txt new.txt
rm unwanted.txt
```

Use `rm -r` only for a directory you have inspected and intend to remove. `rm -rf` is especially dangerous and should not be used casually.

### 8.2 Viewing text

```bash
cat /etc/os-release
head -n 20 file.log
tail -n 50 file.log
tail -f file.log
less file.log
grep -n "error" file.log
find /var/log -type f -name "*.log"
```

### 8.3 Pipelines and redirection

The shell sends command output through standard streams:

- `stdin`: standard input
- `stdout`: standard output
- `stderr`: standard error

```bash
command > output.txt
command 2> errors.txt
command > output.txt 2>&1
command < input.txt
command1 | command2
```

Examples:

```bash
ps aux | grep python
dmesg | tail -n 50
grep -R "CUDA" /usr/local 2>/dev/null
```

Pipeline output should be unambiguous. Add `2>/dev/null` only when intentional; it hides error information.

### 8.4 Wildcards and shell expansion

```bash
ls *.log
ls log?.txt
ls /data/{train,val,test}
echo $HOME
echo "$HOME"
```

Quote variables when their values contain spaces:

```bash
cp "$SOURCE_FILE" "$DESTINATION_DIR/"
```

### 8.5 Environment variables

```bash
echo "$PATH"
echo "$HOME"
env
export MODEL_DIR=/data/models
unset MODEL_DIR
```

Environment variables are inherited by child processes. `LD_LIBRARY_PATH` may add library search directories but should be used carefully because incorrect entries can override system libraries.

Display variables set only for one command:

```bash
CUDA_VISIBLE_DEVICES=0 python3 train.py
```

---

## 9. Package Management

Packages are grouped collections of files, metadata, dependencies, and ownership information managed by a package manager.

Ubuntu and Debian use APT:

```bash
sudo apt update
sudo apt upgrade
apt search package-name
apt show package-name
sudo apt install package-name
sudo apt remove package-name
apt list --installed
dpkg -l | grep package-name
```

Fedora and RHEL-family systems use DNF or RPM:

```bash
dnf search package-name
sudo dnf install package-name
sudo dnf update
rpm -qa | grep package-name
```

Package managers maintain dependency and ownership records. For AI software, prefer the distribution package or official vendor repository when compatibility is important. Virtual environments and container images can also isolate language dependencies.

---

## 10. `/proc` and `/sys`

`/proc` is a virtual filesystem exposing process and kernel information. `/sys` exposes kernel objects and device state.

Useful `/proc` entries include:

| Path | Information |
|---|---|
| `/proc/cpuinfo` | CPU model, features, and processor entries |
| `/proc/meminfo` | Detailed memory usage |
| `/proc/loadavg` | Load average and process scheduling information |
| `/proc/version` | Kernel and compiler build information |
| `/proc/<PID>` | Process-specific status, maps, environment, and file descriptors |
| `/proc/self` | Information about the current process |

Examples:

```bash
cat /proc/cpuinfo
cat /proc/meminfo
cat /proc/version
ps aux
ls -l /proc/$$/exe
```

`/sys` is also virtual. It can expose hardware paths and attributes:

```bash
ls /sys/class/net
ls /sys/class/block
ls /sys/bus/pci/devices
```

Do not assume `/proc` or `/sys` contents are stored on disk. They are interfaces generated by kernel state.

---

## 11. The Linux Boot Process

A typical Linux boot sequence is:

```mermaid
flowchart LR
    A[Firmware: BIOS or UEFI]
    B[Bootloader: GRUB]
    C[Kernel]
    D[Initial RAM filesystem]
    E[PID 1: systemd]
    F[Services and targets]

    A --> B --> C
    B --> D
    C --> E --> F
```

The sequence is:

1. Firmware performs hardware initialization.
2. UEFI or BIOS loads a bootloader.
3. The bootloader loads the kernel and initial RAM filesystem.
4. The kernel initializes CPU, memory, drivers, and core subsystems.
5. The kernel starts the initial userspace process.
6. `systemd` starts configured services and targets.

### 11.1 systemd

`systemd` is a user-space service manager used by many distributions. It manages:

- Services and daemons
- Boot targets
- Dependencies
- Service restarts
- Logging integration
- Timers
- Sockets

It is not the Linux kernel.

```bash
systemctl status
systemctl status nginx
sudo systemctl start nginx
sudo systemctl stop nginx
sudo systemctl restart nginx
sudo systemctl enable nginx
systemctl list-units --type=service --state=running
journalctl -u nginx
journalctl -b
journalctl -xe
```

For a failed AI service or container runtime, inspect its status and logs before changing configuration.

---

## 12. Networking

Linux networking supports local sockets, Ethernet interfaces, Wi-Fi, routing, firewall rules, DNS, and virtual networks used by containers and cloud platforms.

Useful commands:

```bash
ip addr
ip link
ip route
hostname -I
ping -c 4 8.8.8.8
getent hosts google.com
ss -tulpn
curl -I https://example.com
```

- `ip addr` shows interface addresses.
- `ip route` shows routing.
- `hostname -I` prints local IP addresses.
- `ping` tests IP reachability.
- `getent hosts` resolves a hostname through configured name services.
- `ss -tulpn` shows listening TCP/UDP sockets.
- `curl -I` requests HTTP headers.

For SSH access:

```bash
ssh user@host
scp file.txt user@host:/remote/path/
rsync -avh source/ user@host:/remote/path/
```

Use SSH keys instead of passwords where possible and protect private keys with restrictive permissions:

```bash
chmod 600 ~/.ssh/id_ed25519
```

---

## 13. Shared Libraries and C++ Applications

Linux shared libraries normally use the `.so` extension. Windows commonly uses `.dll` files.

Common Linux libraries include:

- `glibc`: C standard library and system-call interface
- `libstdc++`: C++ standard library
- `libpthread`: POSIX threading support
- Vendor libraries: GPU runtimes, CUDA, ROCm, and inference libraries
- Framework libraries: PyTorch, TensorFlow, or custom AI libraries

When a dynamically linked executable starts, the loader maps required libraries into its process. The executable and libraries remain separate files but share the process address space.

```bash
ldd ./hello
ldconfig -p | grep stdc++
readelf -d ./hello | grep NEEDED
```

If a library is missing at runtime:

```text
error while loading shared libraries: libXYZ.so: cannot open shared object file
```

Troubleshoot with:

```bash
ldd ./hello
ldconfig -p | grep XYZ
echo "$LD_LIBRARY_PATH"
```

For a project, verify:

1. The library is installed.
2. The library path is discoverable.
3. Architecture matches, such as `x86_64` versus `aarch64`.
4. ABI versions are compatible.
5. A container or virtual environment is not using stale paths.

---

## 14. Containers and Linux Isolation

Containers use Linux kernel features to provide isolated application environments. They are not separate operating-system kernels.

Common isolation features include:

- **Namespaces:** Separate process, network, mount, user, and other views.
- **Control groups (cgroups):** Limit CPU, memory, I/O, and process resources.
- **Filesystem layers:** Build an image from reusable read-only and writable layers.
- **Capabilities:** Restrict privileged kernel operations.
- **seccomp:** Filter available system calls.

View containerized processes through `/proc` while the container runs. Host process visibility and capabilities depend on the container runtime and configuration.

Important best practices:

- Run containers with the minimum required privileges.
- Avoid `--privileged` unless absolutely necessary.
- Define memory and CPU limits.
- Pin images or use immutable image digests for reproducible deployments.
- Use read-only mounts where possible.
- Keep secrets out of image layers and environment variables when better secrets systems are available.
- Mount datasets and model volumes instead of copying them into every image.

Example Docker commands:

```bash
docker run --rm ubuntu:24.04 cat /etc/os-release
docker ps
docker images
docker logs <container>
docker exec -it <container> bash
```

Docker is not always included in minimal Linux distributions. Install it only from a trusted repository or use a supported container runtime.

---

## 15. Hardware and GPU Information

Inspect CPU and memory:

```bash
lscpu
free -h
cat /proc/cpuinfo
cat /proc/meminfo
```

Inspect PCI devices and storage:

```bash
lspci
lsblk -f
df -h
df -i
```

For NVIDIA GPUs:

```bash
nvidia-smi
nvidia-smi -L
nvidia-smi --query-gpu=name,memory.total,driver_version --format=csv
```

For AMD GPUs:

```bash
rocm-smi
lspci | grep -i amd
```

Not every Linux system will expose a GPU. Availability depends on hardware, drivers, kernel modules, virtualization, container runtime flags, and GPU pass-through configuration.

Check loaded kernel modules:

```bash
lsmod
lsmod | grep -E 'nvidia|amdgpu'
modinfo nvidia
```

---

## 16. Logging and Troubleshooting

### 16.1 Kernel logs

```bash
dmesg
dmesg -T
dmesg --level=err,warn
journalctl -k
journalctl -k -b
```

Kernel logs may reveal driver failures, device errors, memory pressure, I/O errors, and hardware faults.

### 16.2 Service logs

```bash
journalctl -u ssh
journalctl -u docker
journalctl -u nvidia-persistenced
journalctl -b --priority=warning
```

Use the current boot (`-b`) when investigating a recent reboot or service failure.

### 16.3 System resource logs

```bash
uptime
free -h
df -h
df -i
vmstat 1
iostat
ss -s
```

`iostat` may require a package such as `sysstat`.

### 16.4 General troubleshooting process

1. Reproduce the problem and record the exact command or service.
2. Determine whether it affects CPU, memory, disk, network, GPU, permissions, or dependencies.
3. Inspect recent logs and kernel messages.
4. Compare the environment to a known-good host or container.
5. Make one controlled change.
6. Verify the result.
7. Document the fix and keep the original evidence.

Avoid restarting a service repeatedly if the first failure has not been diagnosed. Collect status and logs before and after the change.

---

## 17. Linux in AI Infrastructure

Linux is widely used for AI infrastructure because it provides:

- Mature process and memory isolation
- Native access to accelerators and vendor drivers
- Containers and orchestration support
- Remote administration through SSH
- Scriptable automation
- Flexible networking and storage
- Broad cloud-platform support
- Deep support for Python and C++ AI ecosystems

### Typical AI deployments

| Environment | Linux role |
|---|---|
| Developer workstation | Local Python, C++, GPUs, containers, and IDEs |
| Cloud virtual machine | Training or inference on CPU or GPU |
| Container platform | Reproducible model and framework dependencies |
| Kubernetes cluster | Scheduling, scaling, networking, and storage |
| Slurm cluster | Batch scheduling for training and simulation |
| Model server | GPU allocation, networking, API service, and monitoring |

Linux responsibilities in an AI system commonly include:

- Launching training and inference processes
- Allocating CPU, memory, storage, and GPU resources
- Loading datasets and model files
- Managing shared libraries and runtime dependencies
- Running services and containers
- Sending logs and metrics to monitoring systems
- Enforcing permissions and isolating workloads

---

## 18. Day 1 Practice

Run the following commands on Ubuntu or WSL2.

### 18.1 Identify the system

```bash
cat /etc/os-release
uname -a
uname -r
uname -m
hostname
uptime
```

Record:

- Distribution name
- Kernel release
- Architecture
- Hostname
- Current uptime

### 18.2 Inspect CPU, memory, and storage

```bash
lscpu
free -h
cat /proc/cpuinfo | head -n 25
df -h
df -i
lsblk
```

Identify:

- CPU model
- Logical CPU count
- Total RAM
- Root filesystem capacity
- Available inode count

### 18.3 Explore virtual filesystems

```bash
ls /proc
ls /sys
cat /proc/loadavg
cat /proc/meminfo | head -n 15
ls /sys/class/net
```

### 18.4 Explore processes

```bash
ps aux
ps -eo pid,ppid,user,comm --sort=pid
top
```

Optional exercise:

```bash
sleep 300 &
echo $!
ps -fp <PID>
kill <PID>
```

Replace `<PID>` with the process ID printed by `echo $!`.

### 18.5 Inspect permissions

```bash
mkdir -p ~/linux-lab
cd ~/linux-lab
touch data.txt
chmod 640 data.txt
ls -l data.txt
echo "Linux AI lab" > data.txt
cat data.txt
```

Explain which users can read or modify the file.

### 18.6 Create and run a C++ program

Create `hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello from Linux C++!" << '\n';
    return 0;
}
```

Compile and inspect it:

```bash
g++ hello.cpp -o hello
./hello
ldd ./hello
readelf -d ./hello | grep NEEDED
```

Record which dynamic libraries are loaded. On Linux, shared libraries commonly use the `.so` suffix.

Optional system-call trace:

```bash
strace -c ./hello
```

### 18.7 Inspect networking

```bash
ip addr
ip route
hostname -I
ss -tulpn
getent hosts example.com
```

Identify the primary network interface and whether port `22` is listening.

### 18.8 Inspect GPU support

Run one applicable command:

```bash
nvidia-smi
# or
rocm-smi
```

If no GPU is available, explain whether the absence is caused by hardware, drivers, virtualization, or container configuration.

---

## 19. Practice Questions

1. Is Linux the kernel or the full distribution?
2. What is the difference between user space and kernel space?
3. What happens when a C++ application opens a file?
4. Why might a C++ application depend on `glibc` and `libstdc++`?
5. What does `/proc` represent?
6. Which command prints the kernel release?
7. Why is Linux commonly used for AI infrastructure?
8. What role does `systemd` play in a Linux system?
9. How does virtual memory improve process isolation?
10. What is the difference between a process and a thread?
11. Why might `free` show low available memory even when cache usage is high?
12. How do containers differ from virtual machines?
13. What information does `lspci` provide?
14. What does `ldd` reveal about an executable?
15. Why can an application lose network access when it is moved from a host to a container?

---

## 20. Key Takeaways

- Linux includes a kernel, distributions, applications, libraries, and operational tools.
- Applications run in user space and request protected services through system calls.
- The kernel manages processes, scheduling, virtual memory, filesystems, networking, devices, and hardware.
- `/proc` and `/sys` expose live kernel and system information.
- C++ applications commonly depend on `libstdc++`, `glibc`, vendor libraries, AI frameworks, and GPU runtimes.
- Linux permissions, package management, storage, networking, and logging are foundational to reliable AI infrastructure.
- Containers use Linux kernel isolation but do not include an independent Linux kernel.
- Linux provides a stable foundation for AI workloads on workstations, servers, clusters, clouds, and container platforms.
