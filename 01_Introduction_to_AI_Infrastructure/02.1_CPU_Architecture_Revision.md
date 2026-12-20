# Topic 2 --- CPU Architecture: Revision Notes

> Short revision notes for all six parts. The diagrams are simplified
> learning models, not exact physical CPU layouts.

## Part 1 --- What is a CPU?

**CPU (Central Processing Unit)** executes machine instructions and
coordinates general-purpose work. C++ source is compiled into machine
instructions; the CPU executes those instructions.

-   **CPU:** runs program instructions and application logic.
-   **Memory system:** supplies instructions and data.
-   **GPU:** often accelerates highly parallel AI calculations.
-   **CPU + GPU:** cooperate in many AI applications.

**Flow diagram**

``` mermaid
flowchart TD
    A["C++ source code"] --> B["Compiler"]
    B --> C["Machine instructions"]
    C --> D["CPU executes instructions"]
    D --> E["Program result"]
```

**Remember:** The CPU does not directly understand C++ source code;
compiled machine instructions are executed.

## Part 2 --- Cores, clock speed, cache and registers

-   **Core:** a physical processing unit that can execute instructions.
-   **Clock speed:** cycles per second. 1 GHz = one billion cycles per
    second. One cycle does not necessarily equal one completed
    instruction.
-   **Cache:** small, fast memory near the CPU. L1 is typically
    smallest/fastest, then L2, then L3.
-   **Registers:** tiny, very fast storage locations used directly
    during instruction execution.

**Simplified relationship diagram**

``` mermaid
flowchart TD
    M["Main memory (RAM)"] --> C["CPU cache"]
    C --> R["Registers"]
    R --> A["ALU / execution units"]
    A --> R
    R --> M
    K["Clock signal"] -. "coordinates timing" .-> A
```

**Remember:** Cache keeps useful data close; registers hold the values
the CPU is currently working with. More cores help only when work can be
parallelized.

## Part 3 --- Control Unit and instruction execution

-   **Control Unit (CU):** coordinates instruction execution.
-   **ALU:** performs arithmetic and logical operations.
-   **Program Counter (PC):** holds the address of the next instruction
    to fetch.
-   **Registers:** hold working values and instruction-related state.

**Fetch--Decode--Execute diagram**

``` mermaid
flowchart TD
    A["Program Counter points to next instruction"] --> B["FETCH: get instruction"]
    B --> C["DECODE: determine what it means"]
    C --> D["EXECUTE: perform operation"]
    D --> E["Update result and instruction state"]
    E --> A
```

Example: for `result = a + b`, the CPU gets the required instruction and
values, decodes the addition, and an execution unit performs it.

**Remember:** Fetch → Decode → Execute. Modern CPUs also use techniques
such as pipelining and out-of-order execution, so real execution is more
advanced than this basic model.

## Part 4 --- Sequential vs parallel processing

-   **Sequential:** tasks execute one after another.
-   **Parallel:** independent tasks execute at the same time on
    different execution resources.
-   **Dependency:** a task must wait for the data or result it needs.
-   **Concurrency:** multiple tasks make progress over overlapping
    periods.
-   **Parallelism:** multiple tasks literally execute simultaneously.

**UML-style activity diagram**

``` mermaid
flowchart TD
    S["Start"] --> A["Task A"]
    A --> B["Task B"]
    B --> C["Task C"]
    C --> E["End"]

    P["Parallel start"] --> X["Independent task X"]
    P --> Y["Independent task Y"]
    X --> J["Join / wait"]
    Y --> J
    J --> Z["Continue"]
```

**Remember:** Not every task can run in parallel. Dependencies and
coordination overhead matter.

## Part 5 --- CPU threads and C++ multithreading

-   **Process:** a running program instance with its own address space
    and resources.
-   **Thread:** an execution path inside a process. Threads in one
    process share process resources, but each has its own stack and
    execution state.
-   **Software thread:** created by an application, e.g. `std::thread`.
-   **Hardware thread / logical processor:** execution context exposed
    by CPU hardware.
-   **Scheduler:** operating-system component that schedules software
    threads on available CPU execution contexts.
-   **`join()`:** waits for a thread to finish.
-   **Race condition / data race:** unsynchronized access to shared data
    can produce incorrect results; a C++ data race is undefined
    behavior.
-   **`std::mutex`:** protects shared data by allowing exclusive access
    to a critical section.

**UML-style relationship diagram**

``` mermaid
flowchart TD
    P["Process"] --> T1["Software thread 1"]
    P --> T2["Software thread 2"]
    T1 --> OS["Operating-system scheduler"]
    T2 --> OS
    OS --> H1["Hardware execution context"]
    OS --> H2["Hardware execution context"]
```

**Small C++ pattern**

``` cpp
std::thread t1(task1);
std::thread t2(task2);

t1.join();
t2.join();
```

**Remember:** You can create more software threads than hardware
threads. The OS schedules them. Use synchronization when threads access
shared mutable data.

## Part 6 --- Why CPUs matter in AI infrastructure

The CPU remains essential even when a GPU performs the model's heavy
calculations.

-   **Preprocessing:** validate, resize, transform and batch input data.
-   **ETL:** Extract data, Transform/clean it, and Load it into a
    destination.
-   **Orchestration:** coordinate requests, workers, resources and
    services.
-   **Inference:** small models can sometimes run efficiently on CPUs;
    larger or throughput-sensitive workloads may use GPUs.

**Simplified AI inference flow**

``` mermaid
flowchart TD
    U["Client request / raw data"] --> C1["CPU: receive and validate"]
    C1 --> C2["CPU: preprocess and prepare batch"]
    C2 --> G["GPU or CPU: run model inference"]
    G --> C3["CPU: format result and respond"]
    C3 --> R["Client receives prediction"]
```

**Remember:** CPU and GPU are teammates. The best hardware depends on
model size, latency, throughput, cost and workload.

## Final quick revision

  -----------------------------------------------------------------------
  Part                                Key idea
  ----------------------------------- -----------------------------------
  1\. CPU basics                      CPU executes compiled instructions
                                      and coordinates general work.

  2\. Core / clock / cache /          Processing resources, timing, fast
  registers                           nearby storage and working values.

  3\. Instruction cycle               Fetch → Decode → Execute.

  4\. Sequential / parallel           One after another vs independent
                                      work simultaneously.

  5\. Threads                         Software threads are scheduled onto
                                      hardware execution contexts;
                                      protect shared data.

  6\. AI infrastructure               CPU prepares and coordinates; GPU
                                      often accelerates model
                                      computation.
  -----------------------------------------------------------------------

### Your laptop reference

Your reported AMD Ryzen 5 4600H has **6 physical cores and 12 logical
processors**. Windows reported `MaxClockSpeed` as **3000 MHz**; this WMI
property is not a live clock reading and should not be confused with the
processor's advertised maximum boost frequency.
