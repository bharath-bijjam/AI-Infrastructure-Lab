# AI Infrastructure Layers: Hardware, Software and Operations

> **Core idea:** Hardware provides resources, software makes those resources usable, and operations keeps the AI system secure, reliable and efficient in production.

![Three layers of AI infrastructure](01_three_layers.png)

## 1. The three layers at a glance

| Layer | Main question | Responsibility |
|---|---|---|
| **Hardware** | What resources do we have? | Compute, memory, storage, networking, power and cooling |
| **Software** | How do applications use those resources? | Frameworks, drivers, libraries, containers, serving and orchestration |
| **Operations** | How do we keep the system working? | Deployment, monitoring, security, scaling, recovery and cost |

The layers depend on one another. A powerful GPU is not useful if software cannot use it; good software is not enough if nobody monitors or recovers the service when it fails.

## 2. Hardware layer — the foundation

Hardware is the physical or cloud-provided capacity on which AI workloads run.

- **Compute:** CPUs handle general-purpose work; GPUs and other accelerators perform many mathematical operations in parallel.
- **Memory:** RAM and accelerator memory hold data that processors need quickly.
- **Storage:** SSDs and distributed/object storage hold datasets, model files, checkpoints and logs.
- **Networking:** Connects servers, storage and accelerators. High-speed links matter when many GPUs exchange data.
- **Facilities:** Power, cooling, racks and physical protection keep data-centre equipment operating.

**Why it matters:** Hardware sets important limits on model size, throughput, training time and how many requests can be served.

### Real company example: NVIDIA DGX SuperPOD

![NVIDIA SuperPOD simplified architecture](02_nvidia_superpod.png)

NVIDIA's published SuperPOD architecture combines DGX compute systems, GPU interconnects such as NVLink, high-speed InfiniBand/Ethernet fabrics, storage, management systems and data-centre infrastructure. A large AI computer is not just a pile of GPUs: networking, storage, power, cooling and management are designed as one system.

Source: [NVIDIA DGX SuperPOD reference architecture](https://docs.nvidia.com/dgx-superpod/reference-architecture-scalable-infrastructure-gb200/latest/dgx-superpod-architecture.html).

## 3. Software layer — makes hardware usable

Software connects AI code to hardware and provides tools to build, package, schedule and serve models.

| Category | Examples | What it does |
|---|---|---|
| Frameworks | PyTorch, TensorFlow, JAX | Define and execute model computations |
| Acceleration libraries | CUDA, cuDNN, NCCL, oneDNN | Optimized GPU/CPU operations and communication |
| Containers | Docker / OCI | Package an application with its dependencies |
| Orchestration | Kubernetes | Schedule and manage containers across machines |
| MLOps | MLflow, Kubeflow, Weights & Biases | Track experiments, artifacts and ML workflows |
| Serving | Triton, vLLM and other serving engines | Expose a model for inference requests |

**Example request path:** A Python service loads a model with PyTorch; GPU libraries help execute operations; the service is packaged in a container; an orchestrator places and restarts it; a serving component handles requests.

**Why it matters:** Software hides hardware complexity and makes deployments repeatable. Compatibility between framework, library, driver and hardware versions is important.

### Real company example: Google Cloud TPU

![Google TPU simplified architecture](03_google_tpu.png)

Google designs TPUs specifically for machine-learning computation. A TPU system combines accelerator chips, high-bandwidth memory and a high-speed inter-chip network. Google Cloud exposes TPU resources through managed infrastructure such as TPU VMs and Google Kubernetes Engine; teams can use frameworks such as JAX or PyTorch.

The lesson: the accelerator is only one part. The runtime, framework, topology and cloud management all help the workload use the TPU system.

Sources: [Google TPU architecture](https://docs.cloud.google.com/tpu/docs/system-architecture-tpu-vm) · [TPU v4 configuration](https://docs.cloud.google.com/tpu/docs/v4).

## 4. Operations layer — keeps production reliable

Operations turns a working experiment into a service people can depend on.

### A. CI/CD and model release
A pipeline can test code, build a container, validate a model artifact and deploy a new version. Versioning makes it possible to identify what code, model and configuration are running.

### B. Monitoring and observability
Monitor infrastructure and model-serving behavior:

- **Metrics:** GPU utilization, memory, request rate, error rate, queue depth and latency.
- **Logs:** Events and errors that explain what happened.
- **Traces:** Follow one request across gateways, services and model workers.
- **Alerts:** Notify engineers when service objectives or important thresholds are breached.

Prometheus commonly collects metrics; Grafana visualizes them. Model quality and data drift may need separate evaluation jobs.

### C. Security and governance
Use identity and access controls, encryption in transit and at rest, protected secrets, audit logs and controls for model/data access.

### D. Reliability and scaling
Use health checks, multiple replicas where appropriate, autoscaling, capacity planning, backups/checkpoints and tested recovery procedures.

**Why it matters:** A model that works once in a notebook is not automatically a production service. Operations handles failures, releases, security, performance and cost over time.

### Real company example: Meta's large-scale AI training

![Meta training network simplified architecture](04_meta_network.png)

Meta has publicly described large GPU clusters used for Llama training, with its Grand Teton hardware platform, PyTorch software and high-speed networking. Its engineering articles describe separate frontend networking for data ingestion, checkpoints and logging, and a backend fabric dedicated to GPU-to-GPU training communication.

The lesson: network design and operations must protect the training job from data-transfer bottlenecks and help engineers schedule and operate large clusters.

Sources: [Meta GenAI infrastructure](https://engineering.fb.com/2024/03/12/data-center-engineering/building-metas-genai-infrastructure/) · [Meta RoCE training networks](https://engineering.fb.com/2024/08/05/data-center-engineering/roce-network-distributed-ai-training-at-scale/).

## 5. Putting the layers together: an inference request

![Azure AI infrastructure simplified architecture](05_azure_stack.png)

Imagine a user asks a production chatbot a question:

1. **Request arrives:** An application/API layer authenticates the caller and routes the request.
2. **Software handles it:** The serving process loads the model and prepares the input.
3. **Hardware executes it:** CPU/GPU, memory and network resources perform the computation.
4. **Response returns:** The serving layer sends the result to the application.
5. **Operations observes it:** Metrics, logs and traces record latency, errors and resource usage; alerts help engineers respond.

### Real company example: Microsoft Azure

Azure publicly describes AI infrastructure as a combination of GPU virtual machines, high-performance networking and storage, orchestration/management services such as Azure Kubernetes Service, Azure Batch and CycleCloud, plus monitoring and security services. Its reference architectures also include identity, networking, secrets, monitoring and governance around the AI application.

Sources: [Microsoft Azure AI infrastructure](https://azure.microsoft.com/en-us/solutions/high-performance-computing/ai-infrastructure/) · [Azure AI architecture center](https://learn.microsoft.com/en-us/azure/architecture/ai-ml/).

## 6. Production bottleneck examples

| Symptom | Possible layer/problem | What an engineer investigates |
|---|---|---|
| GPUs are idle while waiting for data | Hardware/data path | Storage throughput, preprocessing and network |
| GPU exists but application cannot access it | Software | Driver, runtime, container and library compatibility |
| Requests become slow during traffic spikes | Software/operations | Queue depth, batching, capacity and autoscaling |
| Service crashes and nobody notices | Operations | Health checks, alerts, logs and recovery |
| Costs rise while utilization stays low | Operations/design | Resource sizing, scheduling and idle capacity |

The **weakest layer can become the system bottleneck**. Measure the end-to-end workload before buying more hardware or changing tools.

## 7. Revision summary

- **Hardware = resources:** compute, memory, storage, network, power and cooling.
- **Software = enablement:** frameworks, drivers, libraries, containers, orchestration and serving.
- **Operations = production discipline:** deployment, monitoring, security, reliability, scaling and cost.

Remember: companies such as NVIDIA, Google, Meta and Microsoft combine all three layers. Their exact internal systems are not fully public; the examples here summarize published architectures and are not claims that every internal component is shown.

## 8. Check your understanding

1. A GPU belongs to which layer?
2. Docker and Kubernetes belong to which part of the stack?
3. Which layer is responsible for monitoring failed requests and rolling back a bad deployment?
4. Why does a multi-GPU training cluster need a high-speed network?
5. If GPUs are powerful but the data pipeline feeds them too slowly, what kind of bottleneck is this?

**Practical exercise:** Draw a three-column diagram for a small chatbot. Put at least three components under Hardware, Software and Operations. Then trace one user request from the API to the model and back.

**Production mindset:** Define the workload, identify its system boundary, set measurable targets, build a small end-to-end path, measure it, and test what happens when something fails.
