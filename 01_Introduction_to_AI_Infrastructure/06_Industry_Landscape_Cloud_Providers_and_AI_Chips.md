# Week 1 – Day 6: Industry Landscape — Cloud Providers & AI Chips

## 1. What this topic is about

The AI infrastructure industry has two closely connected groups:

- **Cloud providers** make computing resources available over the internet.
- **Chip and accelerator companies** design processors that perform the calculations used by AI workloads.

An AI engineering team chooses and combines these resources to train, deploy and operate models.

![AI infrastructure ecosystem component view](diagrams/01_ai_infrastructure_ecosystem_component_view.png)

**Remember:** Cloud provider = access to infrastructure. Chip vendor = processor technology. AI engineer = selects and operates a suitable combination.

---

## 2. Cloud providers

A cloud provider owns or operates data-centre infrastructure and rents computing resources and services to customers.

Instead of buying a GPU server, a team can rent a virtual machine or GPU instance for the time it needs.

### Main providers

| Provider | Examples from its ecosystem | What to remember |
|---|---|---|
| **AWS** | EC2 GPU instances, SageMaker, Bedrock, Trainium | Cloud compute, ML workflows and its own AI accelerator |
| **Microsoft Azure** | GPU virtual machines, Azure Machine Learning, Azure AI services, Maia | Cloud and enterprise services, plus custom accelerator development |
| **Google Cloud** | Compute Engine, Vertex AI, Cloud Storage, TPU | Cloud platform with Google's custom TPU technology |
| **CoreWeave** | GPU cloud infrastructure | Specialist provider focused heavily on GPU compute |
| **Lambda** | GPU cloud and AI infrastructure | Specialist provider focused on GPU access and AI workloads |

### AWS terms

- **EC2 (Elastic Compute Cloud):** Rent virtual computers. GPU-backed EC2 instances provide access to GPU hardware.
- **P4 / P5:** Families of AWS GPU instances. P4 instances use NVIDIA A100 GPUs; P5 instances use NVIDIA H100 GPUs.
- **SageMaker:** Managed services for building, training and deploying machine-learning models.
- **Trainium:** AWS-designed AI accelerator family.

### Google Cloud terms

- **Compute Engine:** Virtual machines.
- **Vertex AI:** Managed platform for building, training and deploying AI/ML models.
- **Cloud Storage:** Object storage for datasets, checkpoints and model files.
- **TPU:** Google's custom machine-learning accelerator.

### Microsoft Azure terms

- **GPU virtual machines:** Cloud VMs with GPU accelerators.
- **Azure Machine Learning:** Services for ML development, training and deployment.
- **Azure AI services:** Managed AI capabilities.
- **Maia:** Microsoft's custom AI accelerator family.

**Important:** Product names, available chips, instance types and regional availability change. The examples above explain the course concepts; check the provider's current documentation before choosing a real instance.

---

## 3. AI chip makers and accelerator vendors

An **AI accelerator** is a processor designed or optimized to speed up the mathematical operations used in AI.

| Company | Hardware / technology | Key idea |
|---|---|---|
| **NVIDIA** | A100, H100 and newer GPU families; CUDA software ecosystem | Widely used general-purpose GPU platform for AI training and inference |
| **Google** | TPU | Custom tensor-processing accelerator used in Google's AI infrastructure |
| **AMD** | Instinct accelerators such as MI300 series; ROCm software | Alternative data-centre GPU platform |
| **AWS** | Trainium | AWS-designed accelerator for AI workloads |
| **Microsoft** | Maia | Microsoft's custom AI accelerator family |
| **Cerebras** | Wafer-scale engine | Uses a very large processor built from a silicon wafer |
| **Graphcore** | IPU (Intelligence Processing Unit) | Alternative processor architecture designed for AI |
| **SambaNova** | Dataflow architecture | Specialized dataflow-based AI systems |

### Hardware vs software: do not confuse them

- **GPU / TPU / Trainium** = hardware that performs computations.
- **CUDA / ROCm** = software platforms and tools that help programs use compatible accelerators.
- **PyTorch / TensorFlow** = machine-learning frameworks used to build and run models.

Example: PyTorch code can run on an NVIDIA GPU through a compatible software stack that includes CUDA.

---

## 4. How cloud and chip companies work together

Cloud providers need processors to build their compute instances. Chip companies need customers and platforms where their processors can be used.

Examples:

1. **AWS + NVIDIA:** AWS offers GPU-backed EC2 instances using NVIDIA accelerators. AWS also develops its own Trainium chips.
2. **Google Cloud + TPU:** Google designs TPUs and makes supported TPU resources available through Google Cloud.
3. **Azure + AI hardware / OpenAI partnership:** Azure provides large-scale cloud infrastructure and has a strategic partnership with OpenAI. Azure also offers NVIDIA GPU infrastructure and Microsoft is developing Maia accelerators.

![Cloud and chip synergy map](diagrams/03_cloud_chip_synergy_map.png)

These are ecosystem examples, not a claim that each partnership is exclusive or that every chip is available in every cloud region.

---

## 5. UML-style deployment view: where the components fit

The following diagram shows a simplified cloud-hosted AI model service. It is a **deployment/component view**, not just a request sequence.

![UML cloud GPU model serving deployment](diagrams/02_uml_cloud_gpu_model_serving_deployment.png)

### Understand each component

1. **User / client:** Sends a prompt or request to the application.
2. **Cloud edge / API:** Receives the request, authenticates the caller, applies limits and routes it.
3. **Application / model server:** Manages queues, loads or accesses the model, prepares inputs and handles outputs.
4. **GPU compute node:** Runs the model's mathematical operations. A machine can contain CPUs, RAM, GPUs and GPU memory.
5. **Cloud support services:** Store model files and logs; provide networking, identity and permissions.
6. **Chip software stack:** Drivers, CUDA or ROCm, compilers and communication libraries allow software to use the accelerator.

A real system may distribute these components across many machines, availability zones and services.

---

## 6. Why do companies build custom AI chips?

Companies such as Google, AWS and Microsoft invest in their own accelerators for several reasons:

- **Cost:** They want to improve the cost of running large workloads.
- **Performance:** They can design hardware for workloads that matter to their services.
- **Control:** They can reduce dependence on external chip supply and control more of the hardware roadmap.

Custom hardware also has trade-offs: software compatibility, developer familiarity, tooling, availability and migration effort. A custom chip is not automatically the best choice for every model.

---

## 7. What AI engineers need to understand

### A. Multi-environment expertise

Understand the basics of more than one cloud platform. Learn how to create compute resources, attach storage, configure networking, deploy workloads and monitor them.

### B. Vendor lock-in vs portability

**Vendor lock-in** means an application depends so heavily on one provider's services or tools that moving elsewhere becomes difficult or expensive.

- Vendor-specific services can be convenient and highly optimized.
- Portable designs can make migration and multi-cloud operation easier.
- Portability may require extra engineering and may not use every provider-specific optimization.

![Vendor lock-in versus portability](diagrams/04_vendor_lockin_vs_portability.png)

### C. Cost-performance optimization

The fastest accelerator is not always the best business choice. Compare:

- Total cost of the compute instance.
- Time required to complete the workload.
- Memory capacity and bandwidth.
- Networking and storage performance.
- Software compatibility and engineering effort.
- Availability and reliability.

**Example:** A more expensive machine may finish a training job sooner. Whether it is worth paying more depends on the total cost and the value of the time saved.

---

## 8. Quick revision table

| Term | Meaning |
|---|---|
| Cloud provider | Company that offers computing resources and services over the internet |
| EC2 | AWS virtual compute service |
| SageMaker | AWS managed ML platform |
| Vertex AI | Google Cloud AI/ML platform |
| GPU instance | Cloud machine with GPU accelerator(s) |
| NVIDIA CUDA | NVIDIA GPU programming platform |
| TPU | Google's Tensor Processing Unit |
| Trainium | AWS AI accelerator |
| AMD Instinct | AMD data-centre accelerator family |
| CoreWeave / Lambda | GPU-focused cloud infrastructure providers |
| Vendor lock-in | Difficulty moving away from a provider's ecosystem |
| Portability | Ability to move workloads between compatible environments |

## 9. Final takeaway

**Cloud providers make infrastructure available. Chip vendors provide processors. AI engineers choose, connect and optimize them to meet workload, performance, cost and reliability requirements.**

### Check your understanding

1. What does AWS EC2 provide?
2. What is the difference between a GPU and CUDA?
3. Why might a cloud provider develop its own AI accelerator?
4. What does vendor lock-in mean?
5. Why might an engineer choose a more expensive GPU instance?

---

## Suggested official learning resources

- AWS EC2: https://aws.amazon.com/ec2/
- Amazon SageMaker: https://aws.amazon.com/sagemaker/
- AWS Trainium: https://aws.amazon.com/machine-learning/trainium/
- Google Cloud Vertex AI: https://cloud.google.com/vertex-ai
- Google Cloud TPU: https://cloud.google.com/tpu
- Microsoft Azure: https://azure.microsoft.com/
- NVIDIA CUDA: https://developer.nvidia.com/cuda-zone
- AMD ROCm: https://rocm.docs.amd.com/
- CoreWeave: https://www.coreweave.com/
- Lambda: https://lambda.ai/
