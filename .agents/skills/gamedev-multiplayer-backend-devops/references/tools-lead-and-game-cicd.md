# Tools Engineering, Lead Standards & Game CI/CD

*Primary sources: Semaphore — "How to Manage CI/CD for Game Development" (https://semaphore.io/blog/how-to-manage-ci-cd-for-game-development-unity,-unreal,-large-binaries); Unity QA Guide (https://unity.com/how-to/testing-and-quality-assurance-tips-unity-projects).*

## 1. Lead Programmer Responsibilities
- Protect architectural clarity, compile times, crash stability, and warning hygiene (treat *new* compiler warnings as regressions).
- Enforce code review checklists: data ownership, frame-time impact, save-schema compatibility, shader validation, and clear rollback path.
- Champion modular interfaces so Gameplay, AI, Graphics, and Audio teams can iterate without stepping on each other's headers.

## 2. Tools Programmer UX Principles
- **Target real artist/designer pain:** Asset importers, shader validators, debug teleport/spawn consoles, string-export checks for LQA, and batch texture/audio converters.
- **Fail loudly with actionable errors:** Never swallow missing files or malformed dimensions; report exact filename, expected format, and fix command.
- **Make tools scriptable & headless:** Every GUI action should have a reproducible CLI command so CI can run identical checks overnight.

## 3. Game CI/CD Pipeline Design
Game pipelines differ from SaaS because of **large binary assets**, **heavy build/shader/import steps**, and **SDK/driver environment sensitivity**:

1. **Repository hygiene:** Track large binary source assets (`.psd`, `.fbx`, `.wav`, raw atlases) with **Git LFS** or external object storage — keep core code fast to clone.
2. **Deterministic environments:** Pin compiler, SDK, engine, and library versions (containers / prebuilt runner images) to eliminate *"works locally, fails in CI"*.
3. **Aggressive caching:** Cache compiled object caches (`ccache`), asset import libraries, and derived shader caches (DDC/Library).
4. **Split pipelines for fast feedback:**
   - *Every commit (fast gate):* `shellcheck`, shader lint (`glslangValidator`), static analysis, compile check, unit/smoke test (`--test-86`).
   - *Merge / nightly (heavy gate):* full multi-platform build matrix in parallel, visual capture diff, soak/endurance tests, packaged release artifacts.
5. **Artifact management:** Store multi-GB build outputs outside CI workspaces with explicit versioning and retention expiry.
6. **Debuggable CI failures:** Log compiler/engine versions, build flags, and key env vars on failure (e.g., `set -x` on failing CI steps without leaking secrets).

## 4. VERAXIS Native Build Alignment
- Keep `derle.sh` and `baslat.sh` clean via `shellcheck`.
- Validate all GLSL shaders with `glslangValidator` before committing render edits.
- Use `ccache` / `mold` locally if build/link times grow; never commit compiled binaries (`Veraxis`), logs, or `graphify-out/`.
