# SpaceSim — Hardware Acceleration

**Status:** proposed architecture · implementation has not started.

SpaceSim should use the capabilities of each computer as effectively as possible while remaining portable. Hardware acceleration is selected automatically at runtime and must always have a correct fallback.

## 1. Design goals

- Use available CPU vector instructions and multiple CPU cores.
- Offload suitable highly parallel work to a supported GPU.
- Keep the same gameplay and simulation features on machines without optional instruction sets or compute-capable GPUs.
- Preserve correctness, numerical stability, and multiplayer authority.
- Make selected execution paths visible in diagnostics.
- Optimize measured bottlenecks rather than maximizing the number of enabled features.

## 2. CPU instruction sets

### x86 and x64

The engine may provide specialized implementations for:

- SSE-family instructions where useful.
- AVX.
- AVX2.
- FMA3.
- AVX-512, with each required subset detected independently (for example, foundation, byte/word, vector-length, or other subsets only when a kernel needs them).

Feature detection must check both processor capabilities and operating-system support for extended register state (including the relevant OSXSAVE/XGETBV state checks). CPU feature bits alone are not sufficient to safely execute AVX-family instructions.

### Other CPU architectures

Where the platform support matrix includes them, provide architecture-appropriate optimized paths such as ARM NEON and SVE. A portable implementation remains available on every supported architecture.

### Safe implementation strategy

- Compile a conservative baseline that does not require optional vector instructions.
- Compile specialized kernels separately or use compiler-supported function multiversioning.
- Dispatch to a kernel only after verifying every feature and OS requirement it uses.
- Do not compile the whole executable with `-march=native` or an equivalent machine-specific target for distributable builds.
- Keep dispatch local to each kernel; an operation may have different optimal paths from another operation.
- Test each optimized implementation against the baseline using operation-specific error tolerances.
- Expose the detected features and selected paths in a diagnostics screen or log.

AVX-512 is not automatically the fastest choice. Some CPUs reduce clock frequency under wide-vector workloads, and some tasks are limited by memory bandwidth or branching. Benchmark the actual SpaceSim workload on representative processors before preferring a wider path.

## 3. GPU compute

Vulkan compute is the first planned cross-vendor GPU compute route, aligned with the initial graphics backend. Direct3D 12 compute can be added with the additional rendering backend.

Potential GPU workloads include:

- Large batches of independent particle or trajectory calculations.
- Procedural terrain, atmosphere, and texture-data generation.
- Large visibility, occlusion, or coverage batches.
- Other kernels shown by profiling to have enough parallel work to offset dispatch and data-transfer costs.

GPU compute is not a universal replacement for CPU simulation. Small jobs, branch-heavy algorithms, tightly coupled rigid-body interactions, and workloads that constantly transfer data may be faster on the CPU.

Every required operation must retain a CPU implementation. GPU results that affect authoritative simulation state need explicit numerical validation, reproducibility rules, and server-authority handling. Where strict deterministic behavior cannot be guaranteed, GPU work can be limited to rendering, prediction, analysis, or other non-authoritative tasks.

Use asynchronous compute and overlapping transfers only where profiling demonstrates a benefit and synchronization is correct.

## 4. Multithreading and heterogeneous jobs

A job system should schedule work across CPU worker threads and supported accelerators. Jobs declare:

- Input/output data and ownership.
- Dependencies and synchronization requirements.
- Whether execution must be deterministic.
- Minimum workload size and eligible execution backends.
- Error and fallback behavior.

CPU vectorization, CPU multithreading, and GPU offload are complementary. They should be selected per task rather than treated as one global performance mode.

## 5. Runtime selection and user settings

Default behavior is automatic:

1. Detect CPU architecture, instruction-set features, and OS-managed vector-state support.
2. Detect available GPU compute capabilities and required API support.
3. Select a compatible implementation for each supported kernel.
4. Use the portable CPU path whenever an optimized path is unavailable or fails validation.
5. Record the selected paths for diagnostics.

A user-facing diagnostics view may show available and active capabilities. Safe overrides can be offered for troubleshooting and benchmarking, but unsupported paths must never be selectable.

## 6. Validation and benchmarks

Required validation includes:

- Startup on CPUs without AVX, AVX2, FMA3, or AVX-512.
- Runtime feature detection under virtual machines and environments that mask CPU features.
- Correct fallback when no supported GPU compute API is available.
- Numerical comparison between baseline, vectorized, multithreaded, and GPU implementations.
- Cross-architecture build and test coverage.
- Performance measurements for orbital propagation, procedural generation, communication geometry, and other profiled hot paths.
- Regression tests for simulation stability and multiplayer consistency.

Performance claims must be based on reproducible benchmarks. Enabling more instruction sets or moving more code to the GPU is not itself proof of a faster engine.

## 7. Implementation order

1. Build the portable C++ baseline and benchmark harness.
2. Add CPU capability detection and safe dispatch.
3. Optimize measured CPU hot paths with vectorization and multithreading.
4. Add diagnostics and fallback tests.
5. Prototype GPU compute on one clearly bounded, sufficiently parallel workload.
6. Expand GPU use only after correctness and performance are demonstrated.
7. Add architecture-specific optimizations as supported platforms and hardware demand justify them.
