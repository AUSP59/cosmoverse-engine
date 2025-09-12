# SECURITY: End-to-end hardening for this repository

> Goal: minimize supply-chain and code risks across identity, repo policy, CI/CD, dependencies, releases, and runtime.

## 1) Threat model (concise)
- Adversaries: typo-squat deps, secret exposure, malicious PRs, CI token exfiltration, tampered releases.
- Surfaces: Git commits, GitHub Actions, third-party actions, package artifacts, plugin loader.

## 2) Mandatory GitHub settings
- Require organization 2FA.
- Default branch protection:
  - Require PRs, no direct pushes.
  - Require status checks: build, tests, CodeQL, Dependency Review, Scorecards, SBOM+scan.
  - Require linear history and “dismiss stale reviews”.
  - Require signed commits and verified GPG/SSH signatures.
  - Require at least 1 code owner review; enable CODEOWNERS.
- Enable “Secret scanning” and “Push protection”.
- Disable GitHub Actions for public forks; restrict to selected workflows.
- Enforce least privilege on repo and org tokens.

## 3) Identity and commit signing (authoritative)
- Git identity:
    git config --global user.name "AUSP59"
    git config --global user.email "alanursapu@gmail.com"
- Prefer SSH-based commit signing (simple) or GPG (auditable).
- SSH signing (recommended):
    git config --global gpg.format ssh
    ssh-keygen -t ed25519 -C "alanursapu@gmail.com"
    git config --global user.signingkey "$(cat ~/.ssh/id_ed25519.pub)"
    git config --global commit.gpgsign true
- GPG signing (alternative):
    gpg --quick-generate-key "Alan <alanursapu@gmail.com>" ed25519 sign 1y
    gpg --list-secret-keys --keyid-format=long
    git config --global gpg.format gpg
    git config --global user.signingkey KEYID
    git config --global commit.gpgsign true
- Add the public key to GitHub (SSH signing or GPG). Enforce “Require signed commits”.

## 4) Secrets management
- Never store secrets in repo. Use GitHub Environments with required reviewers.
- Partition secrets by env: DEV, STAGING, PROD. Rotate quarterly.
- Prefix secrets with purpose (e.g., COSMO_PROD_SIGNING_KEY).

## 5) Dependency and SBOM hygiene
- Lockfiles committed.
- Automated updates via Dependabot; weekly cadence for prod, daily for security patches.
- Generate SBOM (CycloneDX SPDX) on each build; scan with a CVE scanner; fail on criticals.

## 6) CI/CD reference pipeline (GitHub Actions)
- Key stages: checkout → toolchain cache → build/test → SAST (CodeQL) → Dependency Review → SBOM (syft) → VEX/scan (grype) → provenance (SLSA) → artifact signing (cosign).
- Run with least-privilege tokens:
    permissions:
      contents: read
      security-events: write
      id-token: write      # only for signing/provenance
      packages: write      # if publishing
- Example composite workflow snippets:

~~~yaml
name: ci
on:
  push: { branches: [main] }
  pull_request:
permissions:
  contents: read
  security-events: write
  id-token: write
jobs:
  build-test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
        with: { fetch-depth: 0 }
      - name: Set up C++ toolchain
        uses: aminya/setup-cpp@v1
        with: { compiler: clang, cmake: true, ninja: true, vcpkg: true }
      - name: Configure
        run: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCOSMO_ENABLE_TESTS=ON
      - name: Build
        run: cmake --build build -j
      - name: Test
        run: ctest --test-dir build --output-on-failure

  sbom-scan:
    needs: build-test
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: SBOM (CycloneDX)
        uses: CycloneDX/gh-gomod-generatebom@v2
        if: ${{ false }} # replace with syft for C++; kept as template
      - name: Install syft+grype
        run: |
          curl -sSfL https://raw.githubusercontent.com/anchore/syft/main/install.sh | sh -s -- -b /usr/local/bin
          curl -sSfL https://raw.githubusercontent.com/anchore/grype/main/install.sh | sh -s -- -b /usr/local/bin
      - name: SBOM via syft
        run: syft dir:. -o cyclonedx-json > sbom.json
      - name: Scan via grype
        run: grype sbom:./sbom.json --fail-on high

  provenance-and-sign:
    if: github.ref == 'refs/heads/main'
    needs: [build-test, sbom-scan]
    runs-on: ubuntu-latest
    permissions:
      contents: write
      id-token: write
    steps:
      - uses: actions/checkout@v4
      - name: Build artifact
        run: |
          cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
          cmake --build build -j
          tar -czf artifact.tgz -C build .
      - name: Upload artifact
        uses: actions/upload-artifact@v4
        with: { name: cosmoverse-engine, path: artifact.tgz }
      - name: Install cosign
        uses: sigstore/cosign-installer@v3
      - name: Sign artifact (keyless)
        run: cosign sign-blob --yes artifact.tgz --bundle cosign.bundle
      - name: Generate SLSA provenance
        uses: slsa-framework/slsa-github-generator/actions/generator@v2
        with:
          artifact_path: artifact.tgz
          provenance_name: artifact.intoto.jsonl
~~~

## 7) Static analysis and policy
- CodeQL for C/C++. Run on PR and on default branch.

~~~yaml
name: codeql
on:
  push: { branches: [main] }
  pull_request:
permissions:
  security-events: write
  actions: read
  contents: read
jobs:
  analyze:
    uses: github/codeql-action/.github/workflows/codeql-analysis.yml@v3
    with:
      languages: cpp
~~~

- OpenSSF Scorecard for repo posture.

~~~yaml
name: scorecards
on:
  schedule: [{ cron: '0 3 * * 0' }]
  push: { branches: [main] }
permissions:
  security-events: write
  id-token: write
  contents: read
jobs:
  analysis:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - uses: ossf/scorecard-action@v2.3.3
        with:
          results_file: results.sarif
          results_format: sarif
          publish_results: true
      - uses: github/codeql-action/upload-sarif@v3
        with: { sarif_file: results.sarif }
~~~

## 8) Dependency hygiene automation
- Dependabot for actions and C/C++ ecosystems.

~~~yaml
version: 2
updates:
  - package-ecosystem: "github-actions"
    directory: "/"
    schedule: { interval: "weekly" }
  - package-ecosystem: "pip"
    directory: "/tools"
    schedule: { interval: "weekly" }
~~~

## 9) Secret scanning at commit time
- Pre-commit with gitleaks to block pushes.

~~~yaml
repos:
  - repo: https://github.com/zricethezav/gitleaks
    rev: v8.18.4
    hooks:
      - id: gitleaks
        args: ["protect", "--verbose", "--redact"]
~~~

- Local install:
    pipx install pre-commit
    pre-commit install

## 10) Release integrity
- Produce checksums and signatures.
    sha256sum artifact.tgz > artifact.tgz.sha256
    cosign sign-blob --yes artifact.tgz --bundle cosign.bundle
- Attach SBOM and provenance to releases. Verify on download.

## 11) Runtime and binary safety (C++ specifics)
- Enable hardening flags:
    -D_FORTIFY_SOURCE=3, -fstack-protector-strong, -fPIE -pie, -Wl,-z,relro,-z,now
- Sanitizers in CI (nightly): ASan, UBSan, CFI where applicable.
- For plugin loader: validate manifest, version pinning, and signature of plugins.

## 12) Incident response
- Keep CI logs 90 days. Tag security-relevant runs.
- Playbook: revoke tokens → rotate secrets → invalidate releases → hotfix branch.

## 13) SECURITY.md (public policy)
- Reporting: security@your-domain.example or GitHub advisories.
- SLA: Triage 48h, fix 30 days for high/critical.
- Bounty: optional; define scope and exclusions.

## 14) Quick verification checklist (per PR)
- ✓ Signed commits
- ✓ Build + tests pass
- ✓ CodeQL and Dependency Review green
- ✓ SBOM generated and scan clean (no high+)
- ✓ At least one code owner approved
- ✓ No new secrets, no widened permissions

---
**Owner:** AUSP59 · **Contact:** alanursapu@gmail.com · **Status:** enforced