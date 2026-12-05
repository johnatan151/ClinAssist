# ClinAssist

A learning-focused C++20 research assistant for retrieving public clinical guidelines and generating evidence-linked answers. It is not an autonomous diagnostic or treatment system.

Status: first HTTP server prototype. The application listens on `127.0.0.1:8080`, responds to `GET /` with `hello world`, and logs the requested path. Document ingestion, retrieval, LLM inference, citations and automated tests are not implemented yet. The user owns implementation and commits.

## Build and run on Windows x64

Prerequisites: Visual Studio Build Tools with Desktop development with C++, Windows SDK, CMake (3.23 or newer), Git, and Conan 2. Development so far used MSVC 19.52, CMake 4.3.1-msvc1 and Conan 2.35.0. Run commands in an x64 Developer PowerShell from the repository root.

Install Conan if needed using `uv tool install "conan>=2,<3"` (requires uv). Check `conan --version` afterward.

On a new machine, create a default Conan profile with `conan profile detect` if one does not already exist. Use `conan profile show` to check that it targets Windows x86_64 and your installed MSVC compiler; do not copy compiler version settings blindly from another machine.

```powershell
conan install . --output-folder=build-portable -s:h build_type=Debug -s:h compiler.cppstd=20 --build=missing
cmake -S . -B build-portable "-DCMAKE_TOOLCHAIN_FILE=build-portable/conan_toolchain.cmake"
cmake --build build-portable --config Debug
.\build-portable\Debug\ClinAssist.exe
```

In a second terminal, verify the endpoint:

```powershell
curl.exe -i http://127.0.0.1:8080/
```

Expect HTTP 200 with body `hello world`. Stop the server with Ctrl+C. If startup reports a missing dependency DLL, load Conan's generated runtime environment with `.\build-portable\conanrun.ps1` in that terminal before retrying.

After editing C++ code, save, rebuild, and restart the executable. Stop a running server before rebuilding it. The first Conan run can compile dependencies and take substantially longer than normal application builds.

`conanfile.txt` declares Drogon 1.9.14 and generates dependency discovery/build configuration. No manually cloned Drogon repository or `local/drogon` installation is needed for this workflow. Transitive dependencies are not yet locked, so this is a portable setup rather than a fully frozen build.

## Verification status

The developer reported a successful Debug build and browser greeting using `build-portable`. No automated tests or second-laptop build have been run yet. A minimal HTTP smoke check is the next verification improvement.

## Repository contents

Track source code, CMake configuration, the Conan manifest and documentation. Generated builds, local installations, the earlier Drogon source checkout, uploads, models and local editor settings are ignored. Never commit patient data or secrets.

For optional VS Code CMake Tools integration, select an x64 MSVC kit and configure the build directory as `${workspaceFolder}/build-portable` and the toolchain as `${workspaceFolder}/build-portable/conan_toolchain.cmake`. Do not reuse earlier settings pointing to `drogon/build` or `local/drogon`.

## Planning documents

- [Architecture and environment assessment](docs/ARCHITECTURE.md)
- [Milestones, learning exercises, and official reading](docs/ROADMAP.md)
- [Architecture decision record](docs/DECISIONS.md)
- [Pair-programming rules](AGENTS.md)

## Environment snapshot — December 3, 2026

| Check | Observed result |
| --- | --- |
| OS / architecture | Windows x64; runtime reports Windows 10.0.26200; registry reports 25H2, build 26200.9974 |
| OS marketing name | Registry says Windows 10 Home; this may be a legacy label. Edition/name not independently verified |
| Shell | PowerShell 7.6.9 |
| Git | 2.53.0.windows.2; workspace not a Git repository |
| Compiler | cl, clang++, g++ not found on PATH; common LLVM/Visual Studio locations and vswhere not found |
| CMake / Ninja | Not on PATH; common standalone CMake location absent; version unavailable |
| Backend dependencies | Docker, psql, vcpkg, conan not on PATH; common Docker/PostgreSQL/vcpkg/Conan locations not found |
| WSL | Executable exists, but status reports WSL is not installed |
| Python / Node | Python WindowsApps alias exists; interpreter not verified. Node belongs to the Codex bundled runtime, not an established project toolchain |
| CPU | Environment reports AMD64 Family 25 Model 97 Stepping 3; 12 logical processors |
| Storage | Approximately 343 GiB free on C: at inspection |
| RAM / GPU / VRAM | Unverified: CIM access unavailable. NVIDIA folders exist but do not establish GPU model, usable VRAM, or CUDA readiness |

This table is a historical snapshot of the initial inspection, not the current toolchain. The subsequent installed versions and reported verification are recorded above.

## Starting point

The roadmap remains the broader plan. Learning order was adjusted to introduce Drogon through a small applied HTTP exercise before domain modeling. Next: finish verification of the greeting endpoint and establish tests before expanding backend behavior.
