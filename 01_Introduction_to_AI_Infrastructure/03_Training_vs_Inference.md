# Training vs Inference: Two Faces of AI Workloads

> **Training builds the model's learned capability. Inference uses that model to answer new requests.**

![Training vs Inference production infographic](training_vs_inference_infographic.png)

## 1. Training — building AI intelligence

Training is the **learning phase**. The model processes examples, compares its predictions with the expected answers, and adjusts its internal parameters (weights) to improve.

**Example:** A company trains an image model using millions of labelled cat and dog images.

- **Compute-intensive:** GPUs/TPUs perform many calculations in parallel. Large jobs may use multiple machines.
- **Data-hungry:** Storage and data pipelines must feed examples to the compute cluster quickly.
- **Accuracy-focused:** The aim is a capable model that also works on new, unseen examples (generalization).

**Typical infrastructure:** GPU/TPU cluster, high-speed links between machines, fast data storage, training and checkpoint pipelines.

**Tools from the course:** PyTorch DDP, Horovod, DeepSpeed.

## 2. Inference — delivering AI value

Inference is the **use/deployment phase**. A trained model receives new input and produces an output. Its learned parameters are normally used, not updated, for each prediction.

**Example:** A user asks a deployed chatbot, “Explain pointers in C++.” The serving system sends the request to the model and returns its answer.

- **Low latency:** Keep the time between request and response short.
- **High scalability:** Handle traffic increases by adding or adjusting serving capacity.
- **Deployment flexibility:** Run models on cloud GPUs, company servers, edge devices, or mobile devices, depending on model size and requirements.

**Typical infrastructure:** Model-serving processes, API gateway, load balancer, monitoring, and autoscaling.

**Tools from the course:** NVIDIA Triton Inference Server, TorchServe, TensorRT.

## 3. What a production system looks like

A simplified production lifecycle:

```mermaid
flowchart LR
    A[Training data] --> B[Data pipeline and storage]
    B --> C[GPU training cluster]
    C --> D[Trained model and model registry]
    D --> E[Deploy model to serving system]
    F[User or application request] --> G[API gateway]
    G --> H[Load balancer]
    H --> I[Inference server and model]
    E --> I
    I --> J[Prediction or response]
    J --> F
```

**Read it from left to right:** data is used to train a model; the trained model is then deployed to an inference server; applications send requests through an API gateway and load balancer; the server returns predictions.

This is a simplified architecture. Real systems may also include authentication, queues, caching, logging, monitoring, model/version management, and safety checks.

## 4. Training vs Inference at a glance

| Area | Training | Inference |
|---|---|---|
| Main job | Learn from examples | Predict / generate an output |
| Main priority | Model quality and generalization | Latency, reliability, and throughput |
| Compute pattern | Heavy, often long-running | Repeated requests, often always-on |
| Data | Large training datasets | New inputs from users or applications |
| Common infrastructure | GPU cluster, fast storage, distributed training | Model serving, API gateway, load balancer, autoscaling |
| Course tools | PyTorch DDP, Horovod, DeepSpeed | Triton, TorchServe, TensorRT |

## 5. A simple production example

Think of a customer-support chatbot:

1. **Training:** The team trains or fine-tunes a model using suitable text data.
2. **Packaging:** The trained model and its configuration are prepared for deployment.
3. **Serving:** The model is loaded by an inference-serving system.
4. **Request:** A customer sends a question through the application/API.
5. **Routing:** The gateway and load balancer route the request to a healthy serving instance.
6. **Response:** The model generates an answer and the application returns it to the customer.
7. **Operations:** The team monitors response time, errors, traffic, and resource use, then scales capacity when needed.

Training and inference are connected, but they solve different problems. Training may happen periodically; inference is commonly available continuously while the product is in use.

## 6. Remember these four points

- **Training = learning.** It builds or improves the model.
- **Inference = using.** It applies the trained model to new input.
- Training infrastructure is designed around compute, data movement, and model quality.
- Inference infrastructure is designed around fast, reliable responses at the required scale.

> A strong model is only part of a successful AI product. It must also be served reliably and efficiently to users.

---

## Quick self-check

1. A GPU cluster processes millions of labelled examples to improve model weights. Training or inference?
2. A chatbot receives a user's question and generates an answer. Training or inference?
3. Why might a deployed chatbot use a load balancer?
4. What is the difference between latency and scalability?

**Answers:** 1. Training. 2. Inference. 3. To distribute requests across serving instances and avoid overloading one server. 4. Latency is the time taken to respond; scalability is the ability to handle changing or growing demand.
