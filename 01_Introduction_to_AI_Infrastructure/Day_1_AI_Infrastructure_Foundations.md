# Day 1 --- Introduction to AI Infrastructure

## Foundations, compute, workloads, architecture, real-world systems and industry landscape

> **Course:** The Complete Guide to AI Infrastructure: Zero to Hero\
> **Week:** 1\
> **Day:** 1\
> **Topics covered:** 1--6\
> **Practical lab:** "Spin Up Your First AI VM" is listed separately as
> Lab 7 / Day 7 in the course schedule. These notes cover the six Day 1
> theory topics; they do not replace that later lab.

------------------------------------------------------------------------

## How to use these notes

For each topic, follow this pattern:

1.  **Understand the idea** in plain language.
2.  **Study the diagram** and trace the arrows from beginning to end.
3.  **Connect it to a real AI application.**
4.  **Try the recall questions** without looking at the answer.
5.  Explain the topic aloud in your own words.

The aim is not to memorise definitions. The aim is to understand how
compute, data, software and operations work together to make AI systems
possible.

------------------------------------------------------------------------

# 1. What Is AI Infrastructure? The Engine Behind AI

## 1.1 Simple definition

**AI infrastructure is the collection of hardware, software, networks,
storage and operational systems used to build, train, deploy and operate
AI applications.**

Think of an AI application as a car:

-   The **AI model** is like the engine that performs the main job.
-   **GPUs/CPUs** provide the computing power.
-   **Memory and storage** hold the data and model parameters.
-   The **network** moves data between machines and services.
-   **Software frameworks and runtimes** provide the tools that run the
    model.
-   **Monitoring and operations** help keep the system healthy and
    available.

A model by itself is not a complete production AI service. It needs
infrastructure to run reliably and serve users.

## 1.2 Why do we need it?

AI workloads can require:

-   Large amounts of mathematical computation.
-   Large datasets and fast data movement.
-   High memory capacity and memory bandwidth.
-   Fast communication between processors and machines.
-   Reliable services that can handle many requests.
-   Security, monitoring, backups and cost controls.

A small experiment may run on a laptop. A service used by thousands or
millions of people needs a much more carefully designed environment.

## 1.3 The big picture

``` mermaid
flowchart TB
    U[Users / Applications] --> A[AI Application]
    A --> S[Serving Layer / API]
    S --> M[AI Model]
    M --> C[Compute: CPU / GPU / TPU]
    M <--> D[Data and Model Storage]
    C <--> N[Network / Communication]
    O[Operations: Monitoring, Security, Scaling] -. manages .-> A
    O -. manages .-> S
    O -. manages .-> C
    O -. manages .-> D
```

**How to read it:**

1.  A user sends a request through an application.
2.  The serving layer receives the request and passes it to the model.
3.  The model uses compute resources to perform its work.
4.  It may read model files or other data from storage.
5.  Networks connect the components, especially when they are
    distributed across machines.
6.  Operations teams monitor, secure and scale the complete system.

The dotted arrows represent operational oversight across the system;
they are not data-processing steps.

## 1.4 Main building blocks

  -----------------------------------------------------------------------
  Building block          What it does            Simple example
  ----------------------- ----------------------- -----------------------
  Compute                 Performs calculations   CPU, GPU, TPU

  Memory                  Holds data currently    RAM, GPU memory
                          being used              

  Storage                 Keeps data and model    SSD, object storage
                          files                   

  Networking              Transfers data between  Ethernet, cloud network
                          components              

  Software                Runs and manages AI     Linux, drivers, PyTorch
                          workloads               

  Orchestration           Coordinates containers  Kubernetes
                          and services            

  Operations              Keeps systems           Metrics, logs, alerts
                          observable and reliable 

  Security                Controls access and     IAM, encryption,
                          protects data           secrets
  -----------------------------------------------------------------------

## 1.5 Example: asking a question to an AI assistant

``` mermaid
sequenceDiagram
    actor User
    participant App as Chat Application
    participant API as Model API
    participant Model as AI Model Runtime
    participant GPU as GPU
    participant Store as Model Storage

    User->>App: Submit a question
    App->>API: Send request
    API->>Model: Forward prompt
    Model->>Store: Load/read required model data if needed
    Model->>GPU: Run model computation
    GPU-->>Model: Return computation results
    Model-->>API: Generated response
    API-->>App: Response
    App-->>User: Display answer
```

This is a simplified conceptual flow. Real services may keep model
weights loaded in memory, use multiple GPUs, add queues and caches, and
distribute work across many machines.

### Key takeaway

**AI infrastructure is the foundation that allows an AI model to run as
a usable, scalable and reliable system.**

### Check your understanding

1.  Why is an AI model alone not enough to create a production AI
    service?
2.  What is the difference between compute, memory and storage?
3.  Why does networking matter when a model uses multiple machines?

------------------------------------------------------------------------

# 2. CPUs vs GPUs vs TPUs --- Computing Power for AI

## 2.1 Start with the basic idea

A processor executes instructions. Different processor designs are
suited to different kinds of work.

-   **CPU (Central Processing Unit):** A flexible, general-purpose
    processor designed to handle many kinds of tasks, including
    sequential logic and operating-system work.
-   **GPU (Graphics Processing Unit):** A processor designed to perform
    many similar calculations in parallel. This makes it useful for much
    of the matrix and tensor computation used in AI.
-   **TPU (Tensor Processing Unit):** Google's application-specific
    accelerator family designed to speed up machine-learning
    computations.

No processor is automatically "best" for every task. The right choice
depends on the workload, software support, memory, performance,
availability and cost.

## 2.2 Analogy: a team doing a job

Imagine you need to complete 10,000 similar calculations.

-   A CPU is like a small team of versatile specialists. Each person can
    handle different kinds of work and complex decisions.
-   A GPU is like a very large team doing many similar tasks at the same
    time.
-   A TPU is like a specialised production line designed for particular
    machine-learning operations.

This is an analogy, not a literal description of processor cores.

## 2.3 Conceptual comparison

  -----------------------------------------------------------------------------
  Feature           CPU                GPU                    TPU
  ----------------- ------------------ ---------------------- -----------------
  Main design goal  General-purpose    Highly parallel        Specialized ML
                    computing          computation            acceleration

  Strength          Flexible control   Large-scale parallel   Supported
                    and varied tasks   math                   tensor/ML
                                                              operations

  Typical AI role   Data preparation,  Training and inference Training and
                    orchestration,     acceleration           inference on
                    application logic                         supported
                                                              platforms

  Flexibility       Very broad         Broad, with            More specialized
                                       accelerator-specific   
                                       constraints            

  Ecosystem         Broad              Strong AI ecosystem,   Commonly used
                    operating-system   especially CUDA on     through Google's
                    and application    NVIDIA GPUs            ML ecosystem
                    support                                   
  -----------------------------------------------------------------------------

Actual performance depends on the exact processor generation, workload,
software, precision, memory and system configuration.

## 2.4 Why parallelism matters for AI

Many neural-network operations use large arrays of numbers called
**tensors**. Matrix multiplication is one important example.

A simplified matrix operation:

``` text
A = [a b]       B = [e f]
    [c d]           [g h]

C = A × B
```

Each output element is calculated using multiplications and additions.
Several output elements can be computed independently, so the work can
be parallelised.

``` mermaid
flowchart TD
    X[Input tensors] --> W[Matrix / tensor operations]
    W --> P{Can much of the work run in parallel?}
    P -->|Yes| G[GPU / suitable accelerator]
    P -->|No or control-heavy| C[CPU may be a better fit]
    G --> R[Combine results]
    C --> R
    R --> Y[Next model operation]
```

The CPU still plays an important role in a GPU-based system. It commonly
handles application logic, data loading, scheduling and coordination
while the accelerator performs suitable heavy computations.

## 2.5 CPU + GPU working together

``` mermaid
flowchart LR
    U[Application] --> C[CPU]
    C --> L[Prepare data and schedule work]
    L -->|Transfer data| G[GPU]
    G -->|Computed results| C
    C --> O[Continue application / return result]
```

A GPU does not usually replace the CPU. They work together.

## 2.6 What about memory?

Processors need fast access to data.

-   **System RAM** is typically used by the CPU.
-   **GPU memory (VRAM or accelerator memory)** holds data needed by the
    accelerator.
-   Moving data between CPU memory and GPU memory takes time and can
    affect performance.
-   Memory capacity can limit the size of a model, batch or workload
    that fits on one accelerator.

For AI, memory capacity and bandwidth can be just as important as raw
compute performance.

### Key takeaway

**CPUs are flexible general-purpose processors; GPUs accelerate highly
parallel workloads; TPUs are specialized ML accelerators. AI systems
often combine processors rather than choosing only one.**

### Check your understanding

1.  Why can a GPU be effective for matrix-heavy AI calculations?
2.  Does a GPU make the CPU unnecessary? Why not?
3.  What is the difference between memory capacity and compute
    performance?
4.  When comparing accelerators, why should you consider software
    support and cost as well as speed?

------------------------------------------------------------------------

# 3. Training vs Inference --- Two Faces of AI Workloads

## 3.1 Training

**Training is the process of adjusting a model's parameters using data
so that it learns to perform a task.**

A simplified training cycle:

1.  Feed training data into the model.
2.  The model makes a prediction.
3.  A loss function measures how far the prediction is from the target.
4.  Backpropagation calculates how model parameters contributed to the
    error.
5.  An optimizer updates the parameters.
6.  Repeat over many batches and training steps.

The goal is to reduce the model's error on the training objective while
learning patterns that generalize to new data.

## 3.2 Inference

**Inference is the process of using an already-trained model to produce
a prediction or response for new input.**

Examples:

-   An image classifier identifies an object in a new photo.
-   A speech model transcribes a new audio clip.
-   A language model generates a response to a user's prompt.

Inference does not normally update the model's learned parameters.

## 3.3 Training flow

``` mermaid
flowchart TD
    D[Training dataset] --> B[Create batch]
    B --> F[Forward pass: model prediction]
    F --> L[Calculate loss]
    L --> BP[Backpropagation: calculate gradients]
    BP --> OP[Optimizer updates parameters]
    OP --> Q{More training steps?}
    Q -->|Yes| B
    Q -->|No| M[Save trained model]
```

**Important terms:**

-   **Forward pass:** Data moves through the model to produce an output.
-   **Loss:** A numerical measure of prediction error according to a
    chosen objective.
-   **Gradient:** Information about how changing a parameter affects the
    loss.
-   **Backpropagation:** Calculates gradients through the model.
-   **Optimizer:** Uses gradients to update parameters.
-   **Batch:** A group of training examples processed together.

## 3.4 Inference flow

``` mermaid
flowchart TD
    I[New user input] --> P[Preprocess input]
    P --> M[Load/use trained model]
    M --> F[Forward pass]
    F --> O[Prediction / generated output]
    O --> R[Return result to application]
```

For a language model, generation may involve repeatedly predicting the
next token until a stopping condition is reached. The diagram simplifies
this into one model-processing stage.

## 3.5 Training vs inference comparison

  -----------------------------------------------------------------------
  Aspect                  Training                Inference
  ----------------------- ----------------------- -----------------------
  Purpose                 Learn model parameters  Use learned parameters

  Input                   Training examples       New request or data

  Parameter updates       Yes                     Normally no

  Main operations         Forward pass, loss,     Forward pass /
                          backward pass,          generation
                          optimizer               

  Resource pattern        Often sustained,        Depends on request
                          compute-intensive       volume and latency
                                                  target

  Performance concerns    Training time,          Response latency,
                          throughput, convergence throughput,
                                                  availability

  Output                  Trained                 Prediction or generated
                          model/checkpoint        response
  -----------------------------------------------------------------------

## 3.6 Why infrastructure requirements differ

Training may require:

-   Large accelerator capacity.
-   Fast access to training datasets.
-   High-bandwidth communication between accelerators for distributed
    training.
-   Checkpoint storage so progress can be recovered.
-   Scheduling for long-running jobs.

Inference may require:

-   A serving endpoint or API.
-   Low response latency.
-   Enough compute and memory for active models and requests.
-   Scaling as request traffic changes.
-   Monitoring for errors, latency and throughput.

One environment may support both, but production systems often separate
training infrastructure from inference infrastructure because their
performance and operational needs differ.

## 3.7 A model lifecycle

``` mermaid
flowchart LR
    D[Collect and prepare data] --> T[Train model]
    T --> E[Evaluate model]
    E -->|Meets requirements| R[Register / package model]
    E -->|Needs improvement| T
    R --> DEP[Deploy for inference]
    DEP --> MON[Monitor service and model]
    MON --> FB[Feedback / new data]
    FB --> T
```

This is a simplified lifecycle. Real workflows include data validation,
approvals, security checks, versioning and rollback strategies.

### Key takeaway

**Training teaches a model by updating its parameters. Inference uses
the trained parameters to make predictions or generate outputs. Their
infrastructure needs are related but not identical.**

### Check your understanding

1.  What happens during backpropagation?
2.  Does ordinary inference update a model's learned parameters?
3.  Why might training need fast communication between multiple GPUs?
4.  Why does an inference service care about latency?

------------------------------------------------------------------------

# 4. AI Infrastructure Layers --- Hardware, Software, Operations

AI infrastructure can be understood as layers. Each layer provides
capabilities that the layer above it uses.

## 4.1 Three broad layers

### Layer 1 --- Hardware / Infrastructure

The physical or virtual resources:

-   CPUs and GPUs/TPUs.
-   RAM and accelerator memory.
-   SSDs and object storage.
-   Network interfaces and switches.
-   Physical servers or cloud virtual machines.

### Layer 2 --- Software / Platform

The software that makes hardware usable and runs AI workloads:

-   Operating system, often Linux.
-   Device drivers and accelerator libraries.
-   Container runtime such as Docker.
-   AI frameworks such as PyTorch or TensorFlow.
-   Orchestration such as Kubernetes.
-   Model-serving software and APIs.

### Layer 3 --- Operations

The practices and systems used to operate the platform safely and
reliably:

-   Monitoring, logs and alerting.
-   Security, identity and access management.
-   Scaling and capacity planning.
-   Backup, recovery and reliability.
-   Cost management.
-   Deployment processes and incident response.

## 4.2 Layer diagram

``` mermaid
flowchart TB
    subgraph OPS["Layer 3 — Operations"]
        O1[Monitoring and alerts]
        O2[Security and access]
        O3[Scaling, reliability and cost]
    end
    subgraph SW["Layer 2 — Software / Platform"]
        S1[Linux and drivers]
        S2[Containers and orchestration]
        S3[AI frameworks and model serving]
    end
    subgraph HW["Layer 1 — Hardware / Infrastructure"]
        H1[CPU / GPU / TPU]
        H2[RAM / accelerator memory / storage]
        H3[Network and servers]
    end
    OPS --> SW
    SW --> HW
```

The arrows show dependency and management relationships: software relies
on hardware, while operations practices manage the software platform and
underlying resources.

## 4.3 Example: what happens when a model is deployed?

``` mermaid
flowchart TD
    A[Choose cloud or on-premise compute] --> B[Provision CPU, GPU, memory, storage and network]
    B --> C[Install OS, drivers and required libraries]
    C --> D[Package model service in a container]
    D --> E[Deploy and expose service]
    E --> F[Monitor latency, errors and resource usage]
    F --> G{Healthy and sufficient capacity?}
    G -->|Yes| H[Continue serving requests]
    G -->|No| I[Troubleshoot, scale or roll back]
    I --> F
```

## 4.4 Where common technologies fit

  Technology      Main role / layer
  --------------- ---------------------------------------------------------
  Linux           Operating system / software foundation
  NVIDIA driver   Enables supported software to use NVIDIA GPUs
  CUDA            NVIDIA platform and programming model for GPU computing
  Docker          Packages applications and dependencies into containers
  Kubernetes      Orchestrates containerized applications
  PyTorch         AI / machine-learning framework
  TensorFlow      AI / machine-learning framework
  FastAPI         Python framework often used to build APIs
  Prometheus      Metrics collection and monitoring
  Grafana         Monitoring dashboards and visualization

These tools are not interchangeable. For example, Docker packages an
application, while Kubernetes coordinates the deployment and operation
of containers across a cluster.

## 4.5 Analogy: a restaurant

-   **Hardware layer:** Kitchen, ovens, refrigerators and electricity.
-   **Software layer:** Recipes, kitchen workflow and order system.
-   **Operations layer:** Staff coordination, hygiene, quality checks
    and stock management.

A great recipe cannot produce meals if the kitchen has no equipment.
Likewise, powerful GPUs cannot deliver a reliable AI service without
suitable software and operations.

### Key takeaway

**Hardware provides resources, software makes those resources usable,
and operations keeps the complete system reliable, secure and
efficient.**

### Check your understanding

1.  Where does Docker fit, and what problem does it solve?
2.  What is the difference between Docker and Kubernetes?
3.  Why are monitoring and security considered essential parts of
    infrastructure?
4.  Can a system have powerful hardware but still perform poorly because
    of its software or operations?

------------------------------------------------------------------------

# 5. Case Studies --- Infrastructure Behind ChatGPT and DALL·E

> **Important:** The following are conceptual architecture examples to
> help understand the infrastructure behind large AI products. They are
> not claims about the exact private architecture, hardware
> configuration, network topology or internal implementation of any
> particular service.

## 5.1 Case study A --- A ChatGPT-like language assistant

A conversational AI service needs to accept a prompt, process it with a
language model and return generated text.

### Simplified request path

``` mermaid
flowchart TD
    U[User asks a question] --> UI[Web or mobile application]
    UI --> API[API / request handling]
    API --> Q[Queueing, routing or admission control]
    Q --> S[Model serving system]
    S --> M[Language model]
    M --> G[Accelerated computation]
    G --> M
    M --> OUT[Generated tokens / response]
    OUT --> API
    API --> UI
    UI --> U
```

### Infrastructure concepts involved

1.  **Compute:** CPUs handle application and coordination work;
    accelerators can handle much of the model computation.
2.  **Memory:** Model parameters and intermediate computation data need
    to fit in available memory, possibly distributed across
    accelerators.
3.  **Networking:** Requests and responses travel between application,
    serving and compute components. Distributed model systems may also
    need fast internal communication.
4.  **Serving:** A model-serving layer manages requests and executes
    model inference.
5.  **Scaling:** Capacity must respond to changes in request volume.
6.  **Observability:** Teams need to measure latency, errors, throughput
    and resource utilization.
7.  **Safety and security:** Access, data handling and service
    protections are part of production operation.

### Why serving is challenging

-   Many users may send requests at the same time.
-   Different prompts can require different amounts of computation.
-   The system must balance response speed, throughput and cost.
-   Model memory requirements can be substantial.
-   Failures in one component can affect the user experience.

## 5.2 Case study B --- A DALL·E-like image-generation service

An image-generation system accepts a text prompt and produces an image.
The internal model architecture may vary; this example focuses on the
infrastructure workflow rather than a specific model design.

### Simplified flow

``` mermaid
flowchart TD
    U[User enters image prompt] --> API[Application / API]
    API --> V[Validate and prepare request]
    V --> S[Image-generation model serving]
    S --> C[CPU and accelerator resources]
    C --> M[Model performs generation]
    M --> P[Post-process generated image]
    P --> ST[Store or deliver image]
    ST --> R[Return image to user]
```

### Infrastructure concepts involved

-   **Accelerator compute:** Image generation can require substantial
    parallel computation.
-   **Memory:** Model parameters and intermediate tensors use memory.
-   **Storage:** Generated images and model assets may need storage.
-   **Networking:** Inputs, outputs and internal service communication
    require network capacity.
-   **Queues:** A service may queue or schedule work when demand is
    high.
-   **Monitoring:** Operators track failures, latency, resource use and
    service health.

## 5.3 Compare the two examples

  -----------------------------------------------------------------------
  Area                    Language assistant      Image generation
  ----------------------- ----------------------- -----------------------
  Input                   Text prompt /           Text prompt and
                          conversation            possibly other
                                                  conditioning inputs

  Output                  Text or structured      Generated image
                          response                

  Serving concern         Token generation and    Image-generation
                          response latency        completion time

  Storage                 Model assets, logs and  Model assets and
                          related data            generated image files

  Shared infrastructure   Compute, memory,        Compute, memory,
  needs                   networking, serving,    networking, serving,
                          security and monitoring security and monitoring
  -----------------------------------------------------------------------

### Key takeaway

**Different AI products perform different model workloads, but they rely
on the same broad infrastructure building blocks: compute, memory,
storage, networking, software and operations.**

### Check your understanding

1.  Why does a large AI service need a serving layer?
2.  Why are queues and request routing useful?
3.  Which infrastructure needs are shared by language and
    image-generation services?
4.  Why should these diagrams not be treated as exact internal
    architecture diagrams of commercial products?

------------------------------------------------------------------------

# 6. Industry Landscape --- Cloud Providers and AI Chips

## 6.1 Cloud providers

Cloud providers offer computing, storage, networking and managed
services through their platforms. Instead of purchasing and maintaining
every server yourself, you can provision resources when needed and pay
according to the provider's pricing model.

Three major providers in this course are:

-   **AWS --- Amazon Web Services**
-   **Google Cloud**
-   **Microsoft Azure**

Each offers general-purpose virtual machines, accelerator-enabled
instances and services for data, AI and deployment. Names, availability,
prices and regional support change, so always verify current provider
documentation before choosing a resource.

## 6.2 Conceptual cloud workflow

``` mermaid
flowchart TD
    A[Choose cloud provider] --> B[Choose region and availability]
    B --> C[Choose VM / accelerator instance]
    C --> D[Configure CPU, GPU, RAM, storage and network]
    D --> E[Configure identity, access and security]
    E --> F[Launch instance]
    F --> G[Connect and install required software]
    G --> H[Run AI workload]
    H --> I[Monitor usage and cost]
    I --> J[Stop or terminate when finished]
```

The exact steps and service names differ by provider.

## 6.3 High-level provider comparison

  -----------------------------------------------------------------------
  Provider                            General strengths to investigate
  ----------------------------------- -----------------------------------
  AWS                                 Broad cloud service portfolio,
                                      compute choices and AI/ML services

  Google Cloud                        Data and AI services, Google TPU
                                      options and GPU-based compute

  Microsoft Azure                     Enterprise cloud integration,
                                      compute choices and Azure AI
                                      services
  -----------------------------------------------------------------------

There is no universal winner. Choose based on the workload, region,
accelerator availability, pricing, quotas, software compatibility,
support and organizational requirements.

## 6.4 AI chips and accelerators

AI infrastructure uses several processor families. Examples include:

  -----------------------------------------------------------------------
  Chip / family           Organization            High-level description
  ----------------------- ----------------------- -----------------------
  NVIDIA GPUs             NVIDIA                  Widely used
                                                  general-purpose GPU
                                                  accelerators with a
                                                  mature CUDA ecosystem

  AMD Instinct GPUs       AMD                     Data-center
                                                  accelerators for
                                                  high-performance
                                                  computing and AI

  Google TPUs             Google                  Specialized
                                                  machine-learning
                                                  accelerators available
                                                  through Google's
                                                  ecosystem

  AWS Trainium            AWS                     AWS accelerator family
                                                  designed for AI
                                                  training

  AWS Inferentia          AWS                     AWS accelerator family
                                                  designed for AI
                                                  inference
  -----------------------------------------------------------------------

Product capabilities, software support and availability vary by
generation and cloud region. Do not assume every model or framework
supports every accelerator equally.

## 6.5 How to compare cloud AI instances

Do not compare only the hourly price. Evaluate:

1.  **Accelerator model and count:** Which GPU or other accelerator is
    included?
2.  **Accelerator memory:** Can the model and workload fit?
3.  **CPU and RAM:** Are they sufficient to feed and coordinate the
    accelerator?
4.  **Network performance:** Is fast communication needed between
    machines?
5.  **Storage:** Can data be read quickly enough?
6.  **Software compatibility:** Are the required drivers, libraries and
    frameworks supported?
7.  **Availability:** Is the instance available in your preferred region
    and quota?
8.  **Total cost:** Include compute time, storage, network transfer and
    related services.
9.  **Scaling:** Can the system grow or shrink as workload demand
    changes?

## 6.6 Cost awareness: stop paying attention to nothing

Cloud resources can continue generating charges while they are running,
even if you are not actively using them. Depending on the service,
storage, public IP addresses, snapshots and data transfer may also incur
costs.

A safe learning habit:

``` mermaid
flowchart TD
    A[Need a cloud VM for a lab?] --> B[Check price and billing model]
    B --> C[Set budget / billing alerts where available]
    C --> D[Create only the required resources]
    D --> E[Complete the experiment]
    E --> F[Save needed work and evidence]
    F --> G[Stop or terminate resources]
    G --> H[Check remaining billable resources]
```

**Important:** Stopping a VM does not necessarily remove every charge.
Persistent disks, storage, IP addresses and other attached services may
continue to incur costs. Check the provider's billing details and clean
up resources you no longer need.

### Key takeaway

**Cloud platforms provide access to AI infrastructure on demand. The
best choice depends on workload fit, accelerator availability, software
support, region, performance and total cost---not brand name alone.**

### Check your understanding

1.  What is a cloud VM?
2.  Why might a GPU instance cost more than a general-purpose VM?
3.  Why should accelerator memory be checked before launching an
    instance?
4.  What costs might remain after stopping a VM?
5.  Why should you compare total workload cost rather than hourly
    compute price alone?

------------------------------------------------------------------------

# 7. Putting Day 1 Together

The six topics fit into one overall picture:

``` mermaid
flowchart TB
    A[AI application needs infrastructure] --> B[Select suitable compute]
    B --> C[Understand workload: training or inference]
    C --> D[Build the infrastructure layers]
    D --> E[Use hardware and software together]
    E --> F[Deploy and operate the AI service]
    F --> G[Monitor, secure, scale and control cost]
    G --> H[Deliver useful AI capability to users]
```

## 7.1 One complete example

Imagine a company wants to build an image-classification service.

1.  It needs **AI infrastructure** to run the model reliably.
2.  It chooses CPUs for application logic and a suitable accelerator for
    model computation.
3.  It trains the model using labelled images.
4.  It evaluates and saves the trained model.
5.  It packages the inference application and its dependencies.
6.  It deploys the service on suitable compute resources.
7.  It monitors response time, errors, resource usage and cost.
8.  It improves capacity or software when demand or performance
    requirements change.

This example combines all six Day 1 concepts.

------------------------------------------------------------------------

# 8. Day 1 Revision Sheet

## 8.1 Quick definitions

  -----------------------------------------------------------------------
  Term                                Remember it as
  ----------------------------------- -----------------------------------
  AI infrastructure                   The complete foundation used to
                                      build and operate AI systems

  CPU                                 Flexible general-purpose processor

  GPU                                 Processor suited to many parallel
                                      calculations

  TPU                                 Specialized machine-learning
                                      accelerator from Google

  Training                            Learning by updating model
                                      parameters

  Inference                           Using a trained model to produce
                                      outputs

  Tensor                              A multi-dimensional array of values

  Forward pass                        Compute the model output

  Loss                                Measure of error for a training
                                      objective

  Backpropagation                     Calculate gradients

  Optimizer                           Update model parameters using
                                      gradients

  VM                                  A virtual computer running on
                                      shared physical infrastructure

  Cloud                               On-demand computing and related
                                      services

  Container                           A packaged application environment

  Orchestration                       Coordinating deployment and
                                      operation of services

  Monitoring                          Observing system health and
                                      performance
  -----------------------------------------------------------------------

## 8.2 Ten questions to answer without notes

1.  Explain AI infrastructure to a person who has never worked in AI.
2.  Name at least five components of AI infrastructure and explain their
    jobs.
3.  Explain CPU vs GPU vs TPU using an everyday analogy.
4.  Why is parallel computation useful for many AI operations?
5.  Explain training vs inference.
6.  What are the forward pass, loss, backpropagation and optimizer?
7.  Explain the hardware, software and operations layers.
8.  Describe a simplified request flow for a conversational AI service.
9.  Name the three cloud providers covered in this lesson and explain
    what a cloud VM provides.
10. List at least five factors to compare before selecting a GPU-enabled
    cloud instance.

## 8.3 Short answer key

Try answering first. Then check:

1.  It is the hardware, software, network, storage and operational
    foundation that enables AI systems to be built and run.
2.  Examples: compute performs calculations; memory holds active data;
    storage persists files; networking transfers data; software runs
    workloads; operations monitors and manages the system.
3.  CPU is flexible, GPU handles many parallel calculations, TPU is
    specialized for supported ML operations.
4.  Many tensor calculations contain independent operations that can be
    executed simultaneously.
5.  Training updates model parameters; inference uses learned parameters
    to generate predictions or outputs.
6.  Forward pass produces predictions; loss measures error;
    backpropagation calculates gradients; optimizer updates parameters.
7.  Hardware provides resources; software runs workloads on them;
    operations maintains reliability, security, scaling and cost.
8.  User request → application/API → model-serving layer → model
    computation → response.
9.  AWS, Google Cloud and Microsoft Azure; a VM is a virtual computer
    with allocated compute, memory, storage and networking.
10. Accelerator type/count, accelerator memory, CPU/RAM, networking,
    storage, compatibility, availability, scaling and total cost.

------------------------------------------------------------------------

# 9. Day 1 Self-Assessment

Use this checklist honestly:

-   [ ] I can explain AI infrastructure without reading the definition.
-   [ ] I can describe the role of compute, memory, storage and
    networking.
-   [ ] I can compare CPU, GPU and TPU.
-   [ ] I understand why parallelism matters for AI.
-   [ ] I can explain training and inference.
-   [ ] I understand the basic training loop.
-   [ ] I can describe the hardware, software and operations layers.
-   [ ] I can trace a simplified AI request from user to model and back.
-   [ ] I understand what cloud providers and GPU-enabled VMs offer.
-   [ ] I know why cloud cost and cleanup matter.

If you cannot explain an item, revisit that section. It is better to
understand six foundational topics properly than to rush into the next
week.

------------------------------------------------------------------------

# 10. What Comes Next?

According to the course schedule, Day 1 covers the six theory videos
listed in the syllabus and the fundamentals knowledge check.

The course lists **"Lab --- Spin Up Your First AI VM"** as a separate
practical activity under Lab 7 / Day 7. Keep that lab for its scheduled
place. Before creating any cloud resource, check current pricing, region
availability, quotas and billing settings.

## Final message

The central idea of Day 1 is:

> **An AI model is only one part of an AI system. Infrastructure
> supplies the compute, memory, storage, networking, software and
> operational discipline that make the model usable in the real world.**

Build this foundation carefully. Every later topic---Linux, cloud GPUs,
Docker, Kubernetes, CUDA, distributed training, MLOps, model serving and
monitoring---will connect back to these fundamentals.
