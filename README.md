# Cosmoverse Engine

[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE) [![C++20](https://img.shields.io/badge/C%2B%2B-20-informational.svg)](#) [![CI](https://img.shields.io/github/actions/workflow/status/AUSP59/cosmoverse-engine/ci.yml?label=CI)](#) [![CodeQL](https://img.shields.io/github/actions/workflow/status/AUSP59/cosmoverse-engine/codeql.yml?label=CodeQL)](#)

Modern C++20 engine scaffold for real-time apps and tools. Clean core, plugin loader, config, logging, and CLI. Cross-platform with strong CI, security posture, and packaging hooks. Optional OpenGL path and planned C API/WASM bindings.

---

## Features
- Core: thread pool, logger, config, plugin loader, CLI.
- Cross-platform: Linux, macOS, Windows.
- Build systems: CMake first; Bazel (experimental).
- Quality: tests, sanitizers, static analysis.
- Security: signed commits, SBOM, dependency and secret scanning.
- Extensibility: sample plugin and loader ABI.

## Status
- Core, CLI, sample plugin: stable.
- Optional OpenGL “original” renderer: behind flag.
- C API and WASM: planned; headers stubbed until implemented.

## Quick Start

Prerequisites
- CMake ≥ 3.20, a C++20 compiler (Clang, GCC, or MSVC), Ninja optional
- Python 3.9+ for docs/tools
- Git with signed commits enabled

Clone
    git clone https://github.com/AUSP59/cosmoverse-engine.git
    cd cosmoverse-engine

Configure + build (Release with debug info)
    cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCOSMO_ENABLE_TESTS=ON
    cmake --build build -j

Run tests
    ctest --test-dir build --output-on-failure

Run CLI
    ./build/apps/cosmoverse

Windows (MSVC + PowerShell)
    cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCOSMO_ENABLE_TESTS=ON
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

## Optional: OpenGL “Original” Path
Enable and provide deps via vcpkg or system packages.

CMake
    cmake -S . -B build -DCOSMO_BUILD_ORIGINAL=ON \
      -DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake

Expected libraries
- glfw3, glew, glm, OpenGL

Run
    ./build/apps/cosmoverse_original

## Repository Layout
    .
    ├─ apps/                  # CLI, demos
    ├─ benchmarks/            # micro/meso benchmarks
    ├─ include/cosmoverse/    # public headers
    ├─ plugins/sample/        # sample plugin
    ├─ src/                   # core implementation
    ├─ tests/                 # unit tests
    ├─ docs/                  # user and dev docs
    └─ packaging/             # distro templates

## Configuration
Environment variables override defaults.

Examples
    COSMO_LOG_LEVEL=info      # trace|debug|info|warn|error
    COSMO_PLUGIN_PATH=./plugins

Programmatic
    // see include/cosmoverse/config.hpp

## Logging
- Human-readable by default, switchable to JSON for ingestion.

Change level at runtime
    COSMO_LOG_LEVEL=debug ./build/apps/cosmoverse

## Plugins
Build the sample plugin
    cmake -S . -B build -DCOSMO_BUILD_TOOLS=ON
    cmake --build build -j

Load at runtime
    COSMO_PLUGIN_PATH=./build/plugins ./build/apps/cosmoverse

Guidelines
- Stable ABI boundary through C-compatible entry points.
- Validate manifests and versions before loading.

## Testing and Quality

Unit tests
    ctest --test-dir build -R core

Sanitizers (Linux/macOS)
    cmake -S . -B build-asan -DCOSMO_ASAN=ON -DCOSMO_UBSAN=ON
    cmake --build build-asan && ctest --test-dir build-asan

Static analysis
    cmake -S . -B build -DCOSMO_ENABLE_TIDY=ON
    cmake --build build -t clang-tidy

Formatting
    cmake --build build -t clang-format-fix

## Docs

Serve locally (MkDocs)
    pipx run mkdocs serve

Publish via CI on main with GitHub Pages (see docs/).

## Security

Reporting
- Email: alanursapu@gmail.com
- Private advisory preferred for vulnerabilities.

Baseline
- Signed commits required.
- Secret scanning and push protection enabled.
- SBOM + vulnerability scan on each build.
- Provenance and artifact signing on releases.

## Roadmap
- C API: stable header and examples.
- WASM: Emscripten build and demo.
- Renderer integration improvements and ABI tests.
- Expanded plugin samples and templates.
- Bazel parity with CMake.

## Contributing
We welcome issues and PRs. Read CONTRIBUTING.md first. Follow Conventional Commits and keep PRs focused. By contributing you agree to the Code of Conduct.

Identity and signing
    git config --global user.name "AUSP59"
    git config --global user.email "alanursapu@gmail.com"
    git config --global commit.gpgsign true
    git config --global gpg.format ssh

## Release

Versioning
- Semantic Versioning. Breaking changes bump major and include migration notes.

Artifacts
- Tarballs with checksums, SBOM, provenance, and signatures.

## Troubleshooting

Common
- CMake cannot find packages
    Ensure vcpkg toolchain file is set or system packages installed.

- Tests fail on Windows due to POSIX calls
    Use Windows-specific environment APIs; see tests/core notes.

- Plugin fails to load
    Check COSMO_PLUGIN_PATH, ABI version, and manifest validity.

Diagnostics
    COSMO_LOG_LEVEL=debug ./build/apps/cosmoverse

## License
- Apache-2.0. See LICENSE.

## Acknowledgments
- Inspired by modern C++ engine scaffolds and OpenSSF guidance.

---

Owner: AUSP59 • Contact: alanursapu@gmail.com