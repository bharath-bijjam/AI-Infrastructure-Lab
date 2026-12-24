
# LINUX FOUNDATIONS FOR AI ENGINEERS
## Complete Linux Learning Checklist — C++ Developer 



---

# LINUX FOUNDATIONS FOR AI ENGINEERS

## MODULE 008: Why Linux Dominates AI Infrastructure

### What You Learn

- [x] What is Linux?
- [ ] Linux kernel vs Linux operating system
- [ ] Linux distributions — Ubuntu, Debian, Fedora, RHEL
- [ ] Linux architecture
- [ ] User space vs kernel space
- [ ] What happens when an application executes a system call?
- [ ] System calls and their purpose
- [ ] Linux kernel responsibilities
- [ ] Process management by the kernel
- [ ] Memory management by the kernel
- [ ] File system management by the kernel
- [ ] Device drivers and hardware interaction
- [ ] Linux boot process — BIOS/UEFI, bootloader, kernel, init/systemd
- [ ] What is systemd?
- [ ] Linux directory structure overview
- [ ] Linux vs Windows architecture
- [ ] Linux vs WSL2
- [ ] Why Linux is widely used in servers, AI infrastructure and cloud environments
- [ ] Why AI workloads commonly run on Linux
- [ ] Understanding `/proc` and `/sys`
- [ ] Environment variables in Linux
- [ ] Linux shared libraries (`.so`) vs Windows DLLs
- [ ] glibc and libstdc++ basics
- [ ] How a C++ application interacts with the Linux operating system

### Practice

- [ ] Install or open Ubuntu using WSL2.
- [ ] Check Linux distribution using `cat /etc/os-release`.
- [ ] Check kernel version using `uname -r`.
- [ ] Check system architecture using `uname -m`.
- [ ] Check CPU information using `lscpu`.
- [ ] Check memory using `free -h`.
- [ ] Explore `/proc`.
- [ ] Explore `/sys`.
- [ ] Inspect `/proc/cpuinfo`.
- [ ] Inspect `/proc/meminfo`.
- [ ] Compile and execute a basic C++ program in Linux.
- [ ] Identify the boundary between a C++ application, system libraries and the Linux kernel.

---

## MODULE 009: Navigating the Linux Shell — Bash Basics

### What You Learn

- [ ] What is a terminal?
- [ ] What is a shell?
- [ ] Terminal vs shell
- [ ] What is Bash?
- [ ] Linux command structure
- [ ] Command options and arguments
- [ ] Absolute paths vs relative paths
- [ ] Linux case sensitivity
- [ ] Hidden files and directories
- [ ] Linux command history
- [ ] Tab completion
- [ ] Environment variables
- [ ] Understanding the `PATH` variable
- [ ] Shell built-in commands vs external commands
- [ ] `pwd`
- [ ] `ls`, `ls -l`, `ls -a`, `ls -lh`
- [ ] `cd`
- [ ] `mkdir`
- [ ] `touch`
- [ ] `cp`
- [ ] `mv`
- [ ] `rm`
- [ ] `file`
- [ ] `stat`
- [ ] `cat`
- [ ] `less`
- [ ] `head`
- [ ] `tail`
- [ ] `find`
- [ ] `grep`
- [ ] `wc`
- [ ] `sort`
- [ ] `uniq`
- [ ] Basic `awk`
- [ ] Basic `sed`
- [ ] Standard input — stdin
- [ ] Standard output — stdout
- [ ] Standard error — stderr
- [ ] Input and output redirection
- [ ] Pipes (`|`)
- [ ] Command chaining (`&&`, `||`, `;`)
- [ ] Exit status (`$?`)
- [ ] Single quotes vs double quotes
- [ ] Command substitution (`$(command)`)

### Practice

- [ ] Create a directory named `cpp-linux-lab`.
- [ ] Create files and subdirectories inside it.
- [ ] Navigate using absolute and relative paths.
- [ ] List hidden files.
- [ ] Copy, move and delete files.
- [ ] Read large files using `less`.
- [ ] Search for files using `find`.
- [ ] Search text using `grep`.
- [ ] Count lines and words using `wc`.
- [ ] Sort and remove duplicate lines.
- [ ] Redirect command output to a file.
- [ ] Redirect errors separately.
- [ ] Combine commands using pipes.
- [ ] Check command exit status.
- [ ] Compile a C++ program and redirect compiler output into a log file.

---

## MODULE 010: Filesystems, Directories and Permissions

### What You Learn

- [ ] Linux filesystem hierarchy
- [ ] Root directory `/`
- [ ] `/home`
- [ ] `/root`
- [ ] `/etc`
- [ ] `/var`
- [ ] `/tmp`
- [ ] `/usr`
- [ ] `/usr/local`
- [ ] `/bin`
- [ ] `/sbin`
- [ ] `/dev`
- [ ] `/proc`
- [ ] `/sys`
- [ ] `/mnt`
- [ ] `/media`
- [ ] File types in Linux
- [ ] Regular files and directories
- [ ] Symbolic links vs hard links
- [ ] Inodes — basic understanding
- [ ] Users and groups
- [ ] UID and GID
- [ ] `/etc/passwd`
- [ ] `/etc/group`
- [ ] `/etc/shadow` — purpose and access restrictions
- [ ] Root user
- [ ] `sudo`
- [ ] File permissions — read, write and execute
- [ ] Owner, group and others
- [ ] Permission representation — `rwx`
- [ ] Numeric permissions — 755, 644, 700
- [ ] `chmod`
- [ ] `chown`
- [ ] `chgrp`
- [ ] `umask`
- [ ] Setuid and setgid
- [ ] Sticky bit
- [ ] Directory permissions vs file permissions
- [ ] Permission denied errors
- [ ] Executable permissions for C++ binaries
- [ ] File permissions in build directories

### Practice

- [ ] Explore the Linux root directory.
- [ ] Inspect ownership and permissions using `ls -l`.
- [ ] Create files and directories.
- [ ] Change permissions using symbolic notation.
- [ ] Change permissions using numeric notation.
- [ ] Change file ownership where permitted.
- [ ] Create symbolic links.
- [ ] Inspect user and group information.
- [ ] Create and execute a C++ binary.
- [ ] Remove execute permission and observe the error.
- [ ] Restore execute permission.
- [ ] Understand why `chmod -R 777` is unsafe.

---

## MODULE 011: Package Managers — apt, yum and pip

### What You Learn

- [ ] What is a package manager?
- [ ] What is a software repository?
- [ ] Package installation and dependency resolution
- [ ] `apt`
- [ ] `apt update`
- [ ] `apt upgrade`
- [ ] `apt install`
- [ ] `apt remove`
- [ ] `apt search`
- [ ] `apt show`
- [ ] `dnf` and `yum` basics
- [ ] System packages vs language packages
- [ ] What is pip?
- [ ] Python packages
- [ ] Python virtual environments
- [ ] `python -m venv`
- [ ] Activating and deactivating virtual environments
- [ ] `pip install`
- [ ] `pip uninstall`
- [ ] `pip list`
- [ ] `pip freeze`
- [ ] `requirements.txt`
- [ ] Why Python virtual environments are important
- [ ] GCC and G++
- [ ] Clang
- [ ] CMake
- [ ] Make and Ninja
- [ ] GDB
- [ ] Git
- [ ] `build-essential`
- [ ] Development headers
- [ ] Static libraries and shared libraries
- [ ] `pkg-config`
- [ ] Package dependency errors
- [ ] Compiler and linker dependency errors
- [ ] Difference between installing a compiler and installing a runtime library

### Practice

- [ ] Update Ubuntu package lists.
- [ ] Search for a package using `apt search`.
- [ ] Inspect package information using `apt show`.
- [ ] Install GCC/G++.
- [ ] Install CMake.
- [ ] Install GDB.
- [ ] Install Git.
- [ ] Verify compiler versions.
- [ ] Compile a multi-file C++ program.
- [ ] Create a Python virtual environment.
- [ ] Install a Python package using pip.
- [ ] Generate `requirements.txt`.
- [ ] Build a simple C++ program using CMake.
- [ ] Inspect executable dependencies using `ldd`.
- [ ] Identify a missing library or linker error.

---

## MODULE 012: Process Management and Monitoring

### What You Learn

- [ ] What is a process?
- [ ] Process ID — PID
- [ ] Parent process ID — PPID
- [ ] Process vs thread
- [ ] Foreground and background processes
- [ ] Process states
- [ ] Process creation — `fork()`
- [ ] Process execution — `exec()`
- [ ] Process waiting — `wait()` and `waitpid()`
- [ ] Job control
- [ ] `jobs`
- [ ] `bg`
- [ ] `fg`
- [ ] `ps`
- [ ] `pgrep`
- [ ] `top`
- [ ] `htop`
- [ ] `kill`
- [ ] Signals
- [ ] SIGINT
- [ ] SIGTERM
- [ ] SIGKILL
- [ ] SIGHUP
- [ ] SIGSEGV
- [ ] Graceful shutdown vs forced termination
- [ ] Zombie processes
- [ ] Orphan processes
- [ ] CPU usage
- [ ] System load average
- [ ] Memory usage
- [ ] Virtual memory
- [ ] RSS and VSZ
- [ ] Page cache and buffers
- [ ] Swap memory
- [ ] Out-of-memory killer — OOM
- [ ] `free`
- [ ] `df`
- [ ] `du`
- [ ] `vmstat`
- [ ] `iostat` basics
- [ ] Inspecting `/proc/<PID>`
- [ ] CPU-bound vs I/O-bound applications
- [ ] Process memory vs GPU memory

### Practice

- [ ] List running processes using `ps`.
- [ ] Identify PID and PPID.
- [ ] Run a process in the background.
- [ ] Bring a background process to the foreground.
- [ ] Monitor CPU and memory using `top`.
- [ ] Inspect process information in `/proc`.
- [ ] Terminate a process using SIGTERM.
- [ ] Test SIGKILL on a disposable process.
- [ ] Inspect memory using `free -h`.
- [ ] Inspect disk usage using `df -h`.
- [ ] Inspect directory size using `du -sh`.
- [ ] Observe resource usage of a running C++ program.
- [ ] Understand graceful C++ shutdown using a signal handler and a safe termination flag.

---

## MODULE 013: Scripting for Automation in AI Workflows

### What You Learn

- [ ] What is shell scripting?
- [ ] Bash script structure
- [ ] Shebang (`#!/bin/bash`)
- [ ] Script execution permissions
- [ ] Variables
- [ ] Reading user input
- [ ] Positional arguments
- [ ] `$0`, `$1`, `$@`, `$#`
- [ ] Environment variables
- [ ] Command substitution
- [ ] Quoting and escaping
- [ ] `if`, `else`, `elif`
- [ ] `case`
- [ ] `for` loops
- [ ] `while` loops
- [ ] Functions
- [ ] Return status and exit codes
- [ ] stdout and stderr
- [ ] `set -e`, `set -u`, `set -o pipefail`
- [ ] Limitations of shell error handling
- [ ] Checking whether a command exists
- [ ] File and directory validation
- [ ] Error handling
- [ ] `trap`
- [ ] Temporary files
- [ ] Cleanup operations
- [ ] Idempotent scripts
- [ ] Avoiding hardcoded secrets
- [ ] Automating C++ builds
- [ ] Automating C++ test execution
- [ ] Automating Python environment setup
- [ ] Logging and timestamps

### Practice

- [ ] Create and execute your first Bash script.
- [ ] Use variables and command-line arguments.
- [ ] Write scripts using conditions.
- [ ] Write scripts using loops.
- [ ] Create reusable shell functions.
- [ ] Check whether GCC and CMake are installed.
- [ ] Write a C++ build script.
- [ ] Handle build failures using exit codes.
- [ ] Add Debug and Release build options.
- [ ] Write a cleanup script.
- [ ] Capture application output and errors in log files.
- [ ] Execute a test binary and capture its exit status.
- [ ] Create a script to activate a Python virtual environment and run a Python file.
- [ ] Use `trap` for cleanup.
- [ ] Execute scripts from different working directories.
- [ ] Make scripts safe to execute more than once.

---

## MODULE 014: Lab — Set Up Ubuntu for AI Development

### What You Learn

- [ ] Native Linux vs virtual machine vs WSL2
- [ ] Ubuntu installation and initial setup
- [ ] Linux user and sudo configuration
- [ ] Updating package repositories
- [ ] Installing development tools
- [ ] GCC and G++ setup
- [ ] CMake setup
- [ ] GDB setup
- [ ] Git setup
- [ ] Python setup
- [ ] Python virtual environments
- [ ] Installing project dependencies
- [ ] System dependencies vs project dependencies
- [ ] C++ compilation and execution
- [ ] CMake build workflow
- [ ] Debugging with GDB
- [ ] Monitoring CPU, memory and disk
- [ ] NVIDIA GPU visibility in Linux/WSL2
- [ ] NVIDIA driver vs CUDA runtime vs CUDA toolkit
- [ ] CUDA and PyTorch compatibility basics
- [ ] When a CUDA toolkit installation is actually required
- [ ] Reproducible development environments

### Practice

- [ ] Open Ubuntu.
- [ ] Inspect the distribution and kernel.
- [ ] Inspect current user and groups.
- [ ] Check disk, CPU and memory.
- [ ] Install GCC, G++, CMake, GDB and Git.
- [ ] Verify all tool versions.
- [ ] Create a C++ source file.
- [ ] Compile and execute the program.
- [ ] Build a C++ program using CMake.
- [ ] Debug the program using GDB.
- [ ] Create and activate a Python virtual environment.
- [ ] Install Python dependencies.
- [ ] Check GPU visibility using `nvidia-smi` if supported.
- [ ] If supported, verify GPU availability from PyTorch.
- [ ] Record installed tool and runtime versions.
- [ ] Clean and rebuild the C++ project.

---

# ADDITIONAL LINUX SKILLS FOR EXPERIENCED C++ DEVELOPERS

## MODULE C1: C++ Compilation, Linking and Shared Libraries

### What You Learn

- [ ] Complete C++ compilation pipeline
- [ ] Preprocessing
- [ ] Compilation
- [ ] Assembly
- [ ] Linking
- [ ] Source files and object files
- [ ] `.cpp`, `.h`, `.hpp`, `.o`
- [ ] Static libraries — `.a`
- [ ] Shared libraries — `.so`
- [ ] Header search paths
- [ ] Library search paths
- [ ] `-I`, `-L`, `-l`
- [ ] Compiler flags
- [ ] C++ standard selection
- [ ] Debug and optimization flags
- [ ] Symbols and symbol tables
- [ ] Name mangling
- [ ] ABI basics
- [ ] Dynamic linker and loader
- [ ] `ldd`
- [ ] `readelf`
- [ ] `nm`
- [ ] RPATH and RUNPATH
- [ ] `LD_LIBRARY_PATH`
- [ ] Missing shared library errors
- [ ] Undefined reference errors
- [ ] Duplicate symbol errors
- [ ] Runtime library compatibility

### Practice

- [ ] Compile a multi-file C++ application.
- [ ] Generate object files separately.
- [ ] Link object files manually.
- [ ] Create a static library.
- [ ] Link an application against a static library.
- [ ] Create a shared library.
- [ ] Link an application against a shared library.
- [ ] Inspect shared library dependencies using `ldd`.
- [ ] Inspect symbols using `nm`.
- [ ] Inspect ELF information using `readelf`.
- [ ] Reproduce and fix an undefined reference error.
- [ ] Reproduce and fix a missing shared library error.
- [ ] Understand runtime library search paths.

---

## MODULE C2: CMake for Linux C++ Development

### What You Learn

- [ ] What is CMake?
- [ ] CMake vs Make vs Ninja
- [ ] `CMakeLists.txt`
- [ ] `cmake_minimum_required`
- [ ] `project`
- [ ] `add_executable`
- [ ] `add_library`
- [ ] `target_include_directories`
- [ ] `target_compile_features`
- [ ] `target_compile_options`
- [ ] `target_link_libraries`
- [ ] PUBLIC, PRIVATE and INTERFACE
- [ ] `find_package`
- [ ] Imported targets
- [ ] Debug and Release configurations
- [ ] Out-of-source builds
- [ ] CMake generators
- [ ] Ninja generator
- [ ] Build directories
- [ ] CTest basics
- [ ] Testing integration
- [ ] `compile_commands.json`
- [ ] CMake presets basics
- [ ] Dependency management basics
- [ ] Clean and reproducible builds

### Practice

- [ ] Create a CMake-based C++ application.
- [ ] Build a multi-file application.
- [ ] Create a reusable library target.
- [ ] Link an executable against the library.
- [ ] Configure include directories correctly.
- [ ] Configure compiler warnings.
- [ ] Build Debug and Release versions.
- [ ] Generate and use a Ninja build.
- [ ] Add a basic test using CTest.
- [ ] Generate `compile_commands.json`.
- [ ] Perform a clean build.
- [ ] Diagnose a CMake configuration error.

---

## MODULE C3: C++ Debugging and Memory Diagnostics on Linux

### What You Learn

- [ ] GDB architecture and purpose
- [ ] Debug symbols
- [ ] `-g` compiler option
- [ ] Breakpoints
- [ ] Step into and step over
- [ ] Inspecting variables
- [ ] Call stack and backtrace
- [ ] Stack frames
- [ ] Debugging multiple threads
- [ ] Debugging segmentation faults
- [ ] Core dumps
- [ ] `ulimit`
- [ ] AddressSanitizer — ASan
- [ ] UndefinedBehaviorSanitizer — UBSan
- [ ] ThreadSanitizer — TSan
- [ ] LeakSanitizer — LSan
- [ ] Valgrind basics
- [ ] `strace`
- [ ] Debugging file and system-call failures
- [ ] Debugging optimized binaries
- [ ] Difference between compile-time and runtime failures

### Practice

- [ ] Compile a C++ program with debug symbols.
- [ ] Set and use GDB breakpoints.
- [ ] Step through a function.
- [ ] Inspect variables and the call stack.
- [ ] Debug a segmentation fault.
- [ ] Inspect a multithreaded application.
- [ ] Generate and inspect a core dump where supported.
- [ ] Run a program using AddressSanitizer.
- [ ] Identify a memory error using ASan.
- [ ] Run a program using UBSan.
- [ ] Run a small multithreaded program using TSan.
- [ ] Use Valgrind to inspect memory errors.
- [ ] Use `strace` to inspect system calls.
- [ ] Diagnose a missing-file error using `strace`.

---

## MODULE C4: Linux Memory, Threads and Performance

### What You Learn

- [ ] Process virtual address space
- [ ] Stack and heap
- [ ] Memory mapping — `mmap`
- [ ] Page faults
- [ ] RSS vs VSZ
- [ ] Shared memory pages
- [ ] Page cache
- [ ] Swap
- [ ] OOM killer
- [ ] Linux threads
- [ ] Process scheduling
- [ ] Context switching
- [ ] CPU affinity basics
- [ ] Thread inspection
- [ ] `ps -T`
- [ ] `top -H`
- [ ] CPU-bound workloads
- [ ] I/O-bound workloads
- [ ] CPU utilization
- [ ] Memory utilization
- [ ] Application profiling basics
- [ ] `time`
- [ ] `perf` basics
- [ ] `strace -c`
- [ ] Debug vs Release performance
- [ ] Benchmarking basics
- [ ] Measurement noise
- [ ] Identifying bottlenecks using evidence

### Practice

- [ ] Run a CPU-intensive C++ program.
- [ ] Observe CPU usage.
- [ ] Run a multithreaded C++ application.
- [ ] Inspect thread information.
- [ ] Observe memory usage.
- [ ] Compare Debug and Release execution.
- [ ] Measure execution time using `time`.
- [ ] Inspect system-call statistics using `strace -c`.
- [ ] Use `perf stat` if available.
- [ ] Observe memory usage as data size increases.
- [ ] Inspect process memory through `/proc`.
- [ ] Identify whether a workload is CPU-bound or I/O-bound.

---

## MODULE C5: Linux Networking for C++ Developers

### What You Learn

- [ ] Basic networking concepts
- [ ] IP addresses
- [ ] Loopback interface
- [ ] Ports
- [ ] Subnets
- [ ] TCP vs UDP
- [ ] DNS resolution
- [ ] Client-server architecture
- [ ] Socket programming basics
- [ ] Listening sockets
- [ ] Network interfaces
- [ ] Routing table
- [ ] `ip addr`
- [ ] `ip route`
- [ ] `ss`
- [ ] `curl`
- [ ] `getent`
- [ ] `dig` and `nslookup`
- [ ] Listening ports
- [ ] Connection refused errors
- [ ] Address already in use errors
- [ ] DNS resolution failures
- [ ] Firewall basics
- [ ] Localhost networking

### Practice

- [ ] Inspect network interfaces.
- [ ] Inspect IP addresses.
- [ ] Inspect routing information.
- [ ] Check listening ports using `ss`.
- [ ] Test a URL using `curl`.
- [ ] Resolve a domain using `getent`.
- [ ] Inspect DNS information.
- [ ] Write a basic C++ TCP server on localhost.
- [ ] Write a basic C++ TCP client.
- [ ] Observe the listening port.
- [ ] Stop the server and verify the port is released.
- [ ] Diagnose a connection-refused error.
- [ ] Diagnose an address-already-in-use error.

---

## MODULE C6: Linux Services and Logs

### What You Learn

- [ ] What is a daemon?
- [ ] Background services
- [ ] What is systemd?
- [ ] systemd service management
- [ ] `systemctl`
- [ ] Start, stop and restart
- [ ] Enable vs start
- [ ] Service status
- [ ] Unit files
- [ ] Service users and permissions
- [ ] Application logs
- [ ] System logs
- [ ] `journalctl`
- [ ] `tail -f`
- [ ] Log filtering using `grep`
- [ ] Log levels
- [ ] Log rotation basics
- [ ] Understanding service failures
- [ ] Correlating logs with process and port information
- [ ] Avoiding secrets in logs

### Practice

- [ ] Inspect running services.
- [ ] Check a service status.
- [ ] Inspect system logs using `journalctl`.
- [ ] Follow logs in real time.
- [ ] Create a C++ application that writes logs.
- [ ] Filter error messages.
- [ ] Identify a process associated with a service.
- [ ] Inspect a service's listening port where applicable.
- [ ] Understand the difference between a failed process and a failed service.

---

## MODULE C7: Docker and Container Fundamentals

### What You Learn

- [ ] What is containerization?
- [ ] Containers vs virtual machines
- [ ] Docker architecture
- [ ] Docker images
- [ ] Docker containers
- [ ] Image vs container
- [ ] Container lifecycle
- [ ] Containers share the host kernel
- [ ] Linux namespaces basics
- [ ] Linux cgroups basics
- [ ] Container filesystem
- [ ] Port mapping
- [ ] Volumes
- [ ] Bind mounts
- [ ] Environment variables
- [ ] Dockerfile
- [ ] Build and run commands
- [ ] Container logs
- [ ] Container resource limits
- [ ] Multi-stage Docker builds
- [ ] Running C++ applications inside containers
- [ ] GPU container runtime basics
- [ ] Host driver vs container CUDA libraries

### Practice

- [ ] Install Docker if supported in your environment.
- [ ] Check Docker version.
- [ ] Pull a basic Linux image.
- [ ] Run a container.
- [ ] List running containers.
- [ ] Inspect container logs.
- [ ] Stop and remove a container.
- [ ] Write a Dockerfile for a simple C++ application.
- [ ] Build a Docker image.
- [ ] Run the C++ application inside the container.
- [ ] Pass environment variables to the container.
- [ ] Mount a host directory.
- [ ] Understand how container resource limits work.
- [ ] Understand the basic requirements for GPU access from a container.

---

# FINAL LINUX COMPLETION CHECKLIST

## Core Linux Skills

- [ ] Navigate Linux confidently.
- [ ] Understand Linux filesystem structure.
- [ ] Work with users, groups and permissions.
- [ ] Install and manage packages.
- [ ] Understand processes and signals.
- [ ] Monitor CPU, memory and disk.
- [ ] Write Bash automation scripts.
- [ ] Inspect Linux logs.
- [ ] Understand Linux networking basics.
- [ ] Understand systemd services.

## C++ on Linux

- [ ] Compile and link multi-file C++ applications.
- [ ] Understand static and shared libraries.
- [ ] Diagnose linker and runtime library errors.
- [ ] Build applications using CMake.
- [ ] Debug applications using GDB.
- [ ] Use sanitizers to diagnose memory and concurrency issues.
- [ ] Inspect system calls using strace.
- [ ] Understand Linux process and thread behavior.
- [ ] Investigate memory and CPU usage.
- [ ] Understand application performance measurements.

## AI Infrastructure Foundations

- [ ] Understand why Linux is used for AI infrastructure.
- [ ] Understand Linux process and resource management.
- [ ] Understand Python environments and dependencies.
- [ ] Understand GPU visibility and driver/runtime relationships.
- [ ] Understand the basics of containers.
- [ ] Understand how to inspect application failures using logs and system tools.
- [ ] Reproduce a development environment using documented dependencies and versions.

---

## EXPECTED DEPTH

| Area | Expected Level |
|---|---|
| Linux commands and shell | Strong practical |
| Filesystem and permissions | Strong practical |
| Package management | Working knowledge |
| Process and signal management | Strong practical |
| Bash scripting | Working practical |
| C++ compilation and linking | Strong practical |
| CMake | Strong practical |
| GDB and sanitizers | Strong practical |
| Linux memory and threads | Strong practical |
| Performance investigation | Working practical |
| Networking | Working knowledge |
| Services and logs | Working knowledge |
| Docker | Working knowledge |
| Kernel internals | Foundational understanding |

**Target outcome:** Be comfortable developing, building, debugging, monitoring and investigating C++ applications in Linux environments used by modern AI infrastructure teams.
