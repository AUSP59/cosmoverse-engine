# Contributing Guide

Thank you for helping improve this project. This guide explains how to set up your environment, propose changes, write tests and docs, and submit high-quality pull requests.

## 1) Code of Conduct
By participating you agree to follow the Code of Conduct in CODE_OF_CONDUCT.md. Report concerns to: alanursapu@gmail.com.

## 2) Quick start

Prerequisites
- CMake ≥ 3.20, a C++20 compiler (Clang, GCC, or MSVC), Ninja (optional)
- Python 3.9+ for tooling, pipx (optional)
- Git with signed commits enabled

Clone and build
    git clone https://github.com/<your-fork>/cosmoverse-engine.git
    cd cosmoverse-engine
    cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCOSMO_ENABLE_TESTS=ON
    cmake --build build -j

Run tests
    ctest --test-dir build --output-on-failure

Run the CLI
    ./build/apps/cosmoverse

## 3) Workflow

1. Discuss: open an Issue for bugs or proposals. Use templates.
2. Fork: create a feature branch from main.
   - Branch names: feat/<scope>, fix/<scope>, chore/<scope>, docs/<scope>
3. Implement: keep changes small and focused. Update tests and docs.
4. Validate locally: build, test, lint, and run static analysis.
5. Submit PR: reference the Issue, fill the checklist, keep PRs reviewable (< ~400 LOC net).

## 4) Versioning and releases
- Semantic Versioning. Breaking changes require a major bump and migration notes.
- Changelogs generated from Conventional Commits.

## 5) Commit conventions

Conventional Commits (present tense, imperative)
    feat(core): add plugin manifest validation
    fix(config): handle missing env var on Windows
    docs(readme): clarify quick start
    perf(loader): reduce dlopen calls
    test(plugin): add loader error-path tests
    chore(ci): enable ccache on ubuntu-latest

Hard requirements
- One logical change per commit.
- Include tests for fixes and features.
- Sign your commits and enable verified signatures.

Git identity and signing
    git config --global user.name "AUSP59"
    git config --global user.email "alanursapu@gmail.com"
    git config --global commit.gpgsign true
    git config --global gpg.format ssh
    # Set your SSH signing key as documented by GitHub

## 6) Code style and quality (C++20)

Style
- Follow .clang-format. Prefer standard library over custom utils.
- Avoid unchecked raw pointers. Prefer RAII and smart pointers.
- Threading: document ownership and lifetime; avoid data races.
- Errors: use expected/status types or exceptions selectively. No silent failures.
- Public API in include/cosmoverse/*.hpp. Keep headers minimal and stable.

Static analysis
    cmake -S . -B build -DCOSMO_ENABLE_TIDY=ON
    cmake --build build -t clang-tidy

Sanitizers (Linux/macOS)
    cmake -S . -B build-asan -DCOSMO_ASAN=ON -DCOSMO_UBSAN=ON
    cmake --build build-asan && ctest --test-dir build-asan

Formatting
    cmake --build build -t clang-format-fix

## 7) Testing

- Unit tests live under tests/ mirroring src/ structure.
- Cover success and error paths. Aim for meaningful assertions over raw coverage %.
- Determinism: avoid clock/time and network unless mocked.
- Windows: use _putenv_s et al. Avoid POSIX-only calls in cross-platform tests.

Test layout example
    src/core/config_env.cpp
    tests/core/test_config_env.cpp

Run a subset
    ctest --test-dir build -R core

## 8) Build targets

Common CMake options
    -DCOSMO_ENABLE_TESTS=ON|OFF
    -DCOSMO_BUILD_ORIGINAL=ON|OFF     # optional OpenGL path
    -DCOSMO_BUILD_TOOLS=ON|OFF

Vcpkg (optional)
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake

## 9) Documentation

- User and developer docs under docs/.
- Keep examples compilable. Update diagrams or API references when signatures change.
- Local preview (if MkDocs is configured):
    pipx run mkdocs serve

## 10) Dependencies

- Prefer well-maintained libraries. Avoid adding heavy deps for small features.
- Record all new dependencies in CMake/vcpkg and docs.
- No vendored binaries. No secrets in config files.

## 11) Security

- Do not include credentials in code, tests, or CI logs.
- Report vulnerabilities privately to: alanursapu@gmail.com.
- Avoid loading unsigned plugins by default. Validate manifests and versions.

## 12) Performance

- Add benchmarks under benchmarks/ where relevant.
- Provide before/after numbers and methodology in the PR description.

## 13) Pull Request checklist

- [ ] Issue linked and scope agreed.
- [ ] Small, focused PR. Clear title and description.
- [ ] Builds on Linux, macOS, and Windows (where supported).
- [ ] Tests added/updated and passing locally.
- [ ] Clang-format and clang-tidy clean.
- [ ] Docs updated (README, docs/, changelog entry if user-visible).
- [ ] Commits are signed and follow Conventional Commits.
- [ ] No secrets or debug leftovers.

## 14) Maintainers

Review policy
- First response within 2 business days.
- Two approvals required for risky changes. Security-sensitive changes may be reviewed privately.
- Squash-merge by default. Keep commit titles informative.

## 15) Communication

- Issues: bugs, tasks, proposals.
- Discussions: design RFCs, roadmaps.
- Security: email only.

---

Owner: AUSP59 • Contact: alanursapu@gmail.com