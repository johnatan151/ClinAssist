# Proposed architecture

## Environment and stack fit

The proposed stack is reasonable for a C++ learning project, but its combined dependency surface is substantial. Start with a native Windows x64 MSVC toolchain, Windows SDK, and CMake, then propose vcpkg manifest mode when the first external dependency is needed. This is a recommendation, not an accepted installation decision. Microsoft's [C++ setup guide](https://learn.microsoft.com/en-us/cpp/build/vscpp-step-0-installation?view=msvc-170) explains the workload; [vcpkg CMake integration](https://learn.microsoft.com/en-us/vcpkg/users/buildsystems/cmake-integration) explains toolchain files.

Alternative: WSL2/Linux for closer alignment with deployment and easier Unix-oriented tooling. It adds virtualization, another filesystem/toolchain, and setup work; WSL is currently not installed. Do not mix Windows and Linux build artifacts. Native Windows keeps the first exercise smaller; Linux CI can later expose portability problems.

| Technology | Assessment and compatibility boundary |
| --- | --- |
| C++20 / CMake | Appropriate. Select a verified compiler and CMake version before choosing presets; CMake configures a build, while MSBuild or Ninja executes it |
| Drogon | Appropriate asynchronous HTTP boundary; Windows/vcpkg supported by its [installation guide](https://github.com/drogonframework/drogon/wiki/ENG-02-Installation). Enable PostgreSQL support deliberately; keep inference off event-loop threads |
| PostgreSQL / pgvector | Appropriate durable metadata and vector storage. pgvector is a server extension, not merely a C++ library. Native Windows builds need compatible PostgreSQL development files and MSVC; a later Linux container can reduce that setup. See [pgvector](https://github.com/pgvector/pgvector) |
| llama.cpp | Appropriate local generation adapter. Windows CPU and GPU builds are documented; hardware capacity remains unknown. Start CPU validation before considering GPU acceleration; pin a tested revision. See [build guide](https://github.com/ggml-org/llama.cpp/blob/master/docs/build.md) |
| Hosted inference | Appropriate second adapter; choose provider later based on API contract, costs, privacy, and citation behavior. Do not assume identical semantics across providers |
| ONNX Runtime | Viable embedding backend, but runtime execution alone does not supply tokenization, pooling, or model-specific preprocessing. Defer selection until a model contract is defined. See [C++ guide](https://onnxruntime.ai/docs/get-started/with-cpp.html) |
| Poppler C++ | Appropriate page-wise extraction from text PDFs. Windows packaging, enabled C++ wrapper, encoding data, and redistribution licensing need explicit checks. Scanned PDFs require a separate OCR decision. See [Poppler](https://poppler.freedesktop.org/) |
| GoogleTest / CTest | Appropriate: GoogleTest expresses assertions; CTest discovers/runs tests. Introduce GoogleTest after the initial dependency-free smoke check |
| Docker / Actions | Useful later for database integration and reproducibility. Docker is not verified installed; Linux containers need a supported virtualization backend. See [Windows requirements](https://docs.docker.com/desktop/setup/install/windows-install/) |
| React / TypeScript | Appropriate after the backend contract is stable; no frontend setup now |

Use one architecture, compiler ABI, runtime linkage policy, and dependency baseline per build. Avoid mixing MinGW libraries with MSVC libraries or Debug and Release runtime binaries. Explain vcpkg triplets (platform/linkage selections) before using them. Pin dependencies; do not fetch moving branch heads during every build.

## Data flow and responsibilities

Ingestion: public source → archived source version → page extraction → chunks with source spans → embeddings → transactional database storage.

Question answering: validated question → query embedding → filtered retrieval → evidence sufficiency decision → bounded prompt → generation provider → citation validation → answer or abstention.

| Module | Owns | Boundary |
| --- | --- | --- |
| api | HTTP validation, response serialization, status codes | Calls application services; no SQL or prompt construction |
| document_processing | Source validation, extraction, page spans, chunking | Produces provenance-preserving values; no inference |
| embeddings | Text-to-vector conversion and embedding identity | Query/document preprocessing must match |
| database | Schema migrations, transactions, persistence and parameterized SQL | Initially use Drogon's PostgreSQL client rather than adding a second SQL library |
| retrieval | Similarity search policy, metadata filters, ranking | Delegates storage access; returns evidence and scores |
| inference | Local and hosted generation adapters | Shared provider-neutral request/result contract |
| rag | Evidence gating, prompt budget, orchestration and answer validation | Depends on retrieval and generation boundaries, not concrete vendors |
| evaluation | Retrieval relevance, citation support, abstention and latency measurement | Versioned fixtures and reproducible run metadata |
| common | Small shared IDs, provenance and error values | No catch-all utility framework |

Initially these are logical modules in one executable, not microservices or nine mandatory libraries. Add CMake library targets as real boundaries emerge. A composition root in the executable constructs dependencies and passes references/ownership explicitly (dependency injection). Use RAII for files, database handles and model contexts: object lifetimes release resources even on exceptions. Define ownership and shutdown before adding worker threads.

## Provider contracts

One generation interface serves both local llama.cpp and hosted implementations. A request contains prompt/messages, generation limits and a deadline; a result contains text, completion status, provider/model identity, and available usage metadata. Surface timeout, cancellation, unavailable backend, malformed response and truncation distinctly. Test using a deterministic fake provider. The pipeline selects a provider through construction/configuration rather than branching on vendor names throughout orchestration.

Keep embeddings separate from generation: embeddings produce vectors with dimensions and model/preprocessing identity, while generation produces text. Interfaces are justified at these external boundaries; ordinary parsing and chunking can be plain functions. Begin with non-streaming results and bounded execution; defer an async/streaming abstraction until needed. A synchronous contract must not imply blocking a Drogon event-loop thread.

Direct llama.cpp library integration teaches C/C++ lifetime management but exposes API churn and model-context concurrency constraints. An external llama-server adapter provides process isolation but adds HTTP/process management. Prefer a direct adapter provisionally; settle the choice at the local inference milestone after a small compatibility experiment.

## Provenance and storage model

- Document: stable document ID, title, organization, canonical URL, publication/update date (nullable with unknown explicitly recorded), retrieval time and license/usage information.
- Source version: immutable ID, content hash, archived PDF location, original filename, extraction tool/version and ingestion status. A changed PDF creates a new version.
- Page: source-version ID, one-based physical PDF page index and optional printed page label. Never conflate printed labels with physical positions.
- Chunk: ID, source-version ID, text, ordered page spans and offsets, section heading when reliable, chunker version and text hash. Prefer page-local chunks first; multi-page chunks must retain every span.
- Embedding: chunk ID, model/revision, tokenizer/preprocessing/pooling/normalization identity, dimensions and vector. Never compare incompatible embedding spaces; re-embed into a new versioned collection.
- Answer citation: server-issued evidence ID resolving to a retrieved chunk, source version, verified page and supporting excerpt. The model cannot supply authoritative URLs or page metadata.

Store originals outside Git and index their immutable locations in PostgreSQL. Ingestion should be idempotent by source hash and processing version, and expose incomplete/failed states instead of searchable half-imports. Use transactions and explicit migrations. Start exact vector search; add approximate indexing only after measuring retrieval quality and corpus size.

## Risks and mitigations

| Risk | Planned control / verification |
| --- | --- |
| C++ dependency and ABI failures | One toolchain/triplet; pinned baseline; smallest dependency added per milestone; clean build and DLL loading checks |
| Local inference capacity | Verify RAM, GPU/VRAM and drivers first; budget weights plus context/KV cache and runtime overhead; benchmark small licensed model later, with timeout and bounded concurrency |
| Rapid llama.cpp API changes | Pin tested revision; contain handles and conversions inside adapter; contract tests and upgrade notes |
| PDF reading order, tables, symbols, headers | Small redistributable golden PDFs with manual page comparison; detect blank/scanned pages; fail or flag extraction rather than invent content; OCR deferred |
| Malformed/untrusted PDF | File/page/time limits, maintained parser version, controlled ingestion; later process isolation review |
| Misleading evidence | Version/date/source filters, retrieval-only inspection, supporting excerpt checks and documented conflicting guidance |
| Fabricated or unsupported answer | Reject unknown citation IDs; distinguish valid reference from actual claim support; evaluate support manually on curated cases; never treat similarity score as clinical confidence |
| Insufficient evidence | Explicit abstention result for no/weak/conflicting evidence; calibrate policy on labeled questions, not arbitrary universal score thresholds |
| Prompt injection in source text | Delimit evidence as untrusted data; no tools/actions granted to retrieved content; adversarial fixtures |
| Healthcare misuse / privacy | Research-only scope, public/synthetic data, visible limitations, no diagnosis/treatment automation; no real patient data in requests, logs or fixtures |
| Licensing / distribution | Check document reuse rights, model terms and all dependency licenses before distributing; public availability does not imply redistribution permission |
| Hosted reliability / secrets | Environment-based secrets later, redacted logs, timeouts, rate limits, bounded retries and no automatic provider switch with hidden data disclosure |

## Proposed repository structure (future, not created)

```text
ClinAssist/
  AGENTS.md
  README.md
  CMakeLists.txt
  CMakePresets.json
  vcpkg.json                 # only when first external dependency is approved
  apps/clinassist/           # main and dependency construction
  include/clinassist/        # shared/public headers only as needed
  src/
    api/
    document_processing/
    embeddings/
    retrieval/
    database/
    inference/
    rag/
    evaluation/
    common/
  tests/
    unit/
    integration/
    fixtures/               # small licensed public/synthetic inputs
  migrations/
  docs/
    ARCHITECTURE.md
    ROADMAP.md
    DECISIONS.md
  frontend/                 # deferred
  .github/workflows/        # deferred
```

Create directories when used. Build outputs, secrets, source corpus archives and models will need ignore rules in a future authorized milestone; none are created now.
