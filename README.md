# Ultra-Low Latency Limit Order Book
This project is a high-performance, deterministic Matching Engine built in C++. It is designed to process millions of financial orders per second with sub-microsecond latency. The engine maintains a "Limit Order Book" for a single asset, matching buy and sell requests based on Price-Time Priority.

## Key Objectives
- Deterministic Latency: Eliminate "jitter" caused by the OS or language runtime by avoiding dynamic memory allocation during the critical path.
- Memory Efficiency: Utilize custom memory pools and intrusive data structures to ensure data locality and minimize cache misses.
- Throughput: Achieve a processing rate exceeding 2 million orders per second.
- Correctness: Implement a rigorous matching algorithm that handles partial fills, full fills, and cancellations with atomic-like precision.

## Architectural Decisions
1. Zero-Allocation Critical Path : Traditional C++ applications use new and delete or standard containers like std::list. In a low-latency context, these are "poison" because they trigger system calls and heap fragmentation.Solution: I implemented a Static Arena Allocator (Memory Pool) that pre-allocates all necessary Order structs at startup.
2. Intrusive Doubly-Linked Lists to maintain Time Priority at each price level, orders must be stored in a queue.The Problem: std::vector is slow for middle-removals (cancellations), and std::list has poor cache locality.The Solution: I embedded next and prev pointers directly into the Order struct. This allows for $O(1)$ removal and insertion while keeping the data in the contiguous memory pool.
3. SPSC Queue: Implement a Single-Producer Single-Consumer (SPSC) lock-free ring buffer.

## Tech Stack
- Language: C++20/23 (utilizing std::atomic, alignas, and scoped enums).
- Build System: CMake.
- Profiling/Benchmarking: Google Benchmark
