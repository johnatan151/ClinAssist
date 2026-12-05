# Architecture decision record

## ADR-009 — Conan-managed application dependencies

Date: December 4, 2026. Status: accepted through the user's selection and implementation.

Use Conan 2 with a root conanfile.txt requiring Drogon 1.9.14, CMakeDeps and CMakeToolchain. This supersedes the proposed vcpkg choice in ADR-005/006 and the temporary manual Drogon installation workflow. Generate integration files separately on each machine into build-portable; do not commit generated toolchains or cache paths. Keep the same provider/module architecture.

The user reported a successful Debug build and HTTP greeting with this setup. A second-machine build and automated tests remain pending. The top-level Drogon version is pinned; a transitive dependency lockfile remains future work. The learning order now introduces a minimal HTTP server before domain-model exercises to support applied learning.

Date: December 3, 2026. Accepted entries below reflect explicit project requirements; proposed entries are recommendations awaiting review, not permissions to install or implement.

## ADR-001 — Mentored implementation

Status: accepted (user requirement).

The user writes most application code. Explain concepts first, assign small tasks, review attempts, and work on one implementation milestone per session. No automatic commits. This prioritizes understanding over delivery speed and makes milestones smaller.

## ADR-002 — C++20 modular backend

Status: accepted direction (user requirement); concrete build/toolchain details pending.

Use C++20 and separation of API, document processing, embeddings, database, retrieval, inference, RAG and evaluation responsibilities. Avoid unnecessary abstraction. Proposed initial deployment is one process; module folders need not all become separate libraries.

## ADR-003 — Interchangeable generation providers

Status: accepted (user requirement).

Local and hosted generation share a provider-neutral interface so RAG orchestration does not change when providers change. Proposed contract includes limits, deadlines, completion status and typed failures. Embeddings have a separate contract because vectors and model compatibility are distinct from generated text. Exact APIs remain implementation exercises.

## ADR-004 — Evidence provenance and research scope

Status: accepted (user requirement).

Only public documents and synthetic data in the prototype. Preserve source versions, page numbers, publication dates and metadata; abstain without sufficient evidence; no autonomous diagnosis/treatment and no invented citations. Proposed storage uses immutable source hashes, one-based physical page indices plus optional printed labels, and server-resolved citation IDs. Valid citation identity alone does not establish clinical claim support.

## ADR-005 — Native Windows first

Status: proposed.

Start with MSVC x64, Windows SDK and CMake; introduce vcpkg manifests at the first dependency milestone. Alternative is WSL2/Linux. Native Windows reduces initial environment changes; WSL2 may simplify later dependencies and deployment alignment but adds virtualization and a separate environment. Revisit if a small Poppler/pgvector compatibility experiment reveals unacceptable friction. No installations approved or performed.

## ADR-006 — Incremental dependency introduction

Status: proposed.

Start with a dependency-free executable/CTest smoke test; add GoogleTest for domain behavior and Drogon for HTTP later. Use Drogon's PostgreSQL client initially rather than maintaining two database stacks. Pin a vcpkg baseline and model/runtime revisions when selected. Alternative is adopting all dependencies immediately, which makes failures harder to isolate and increases initial learning load.

## ADR-007 — Retrieval before generation

Status: proposed.

Build a page-verifiable retrieval-only prototype before local/hosted inference and RAG. Start with exact vector search; add approximate indexes after measuring quality and scale. This isolates extraction/retrieval failures from generation failures, at the cost of a later conversational demo.

## ADR-008 — Deferred choices

Status: open.

- Embedding model/runtime, tokenizer, pooling, normalization and dimensions: choose using a small documented compatibility and quality test.
- Local model size, quantization and CPU/GPU backend: verify RAM/VRAM and model terms before downloads.
- Direct llama.cpp integration versus external server: direct integration provisionally preferred for C++ learning; API churn/process isolation trade-off to resolve at milestone 10.
- Native PostgreSQL/pgvector versus Linux container: resolve at milestone 4 with explicitly approved setup; Docker/WSL are not prerequisites for milestone 1.
- Hosted provider: select official API, cost/privacy constraints and failure contract before implementation.
- Poppler wrapper packaging and redistribution terms; OCR, scanned documents and complex table handling: verify before claiming document coverage.
- Evidence sufficiency thresholds and evaluation release gates: define from curated labeled cases; do not interpret cosine similarity as a confidence probability.

For later decisions record: status, context, chosen option, alternatives, consequences, validation evidence and any superseded ADR. Do not mark a proposal accepted without an actual decision.
