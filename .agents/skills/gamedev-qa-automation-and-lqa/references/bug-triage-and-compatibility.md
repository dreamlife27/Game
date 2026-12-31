# Bug Triage, Severity Matrices & Compatibility

*Primary sources: Software Testing Magazine — "Bug Prioritization and Triage Frameworks for Game QA" (https://www.softwaretestingmagazine.com/knowledge/bug-prioritization-and-triage-frameworks-for-game-qa/); Unity QA Guide (https://unity.com/how-to/testing-and-quality-assurance-tips-unity-projects).*

## 1. Why Static Severity Labels Fail
Labels like `minor` / `major` / `critical` ignore **reach**, **timing**, and **business/trust impact**. Always evaluate four signals together:
1. **Gameplay impact:** Blocks progress, breaks saves, or alters fair outcomes?
2. **Monetization / economy flow:** Corrupts prices, rewards, currency, or stores?
3. **Compliance / legal / audit risk:** Violates platform TRC, ratings, or licensing?
4. **Technical scope & regression risk:** How risky/expensive is the fix right before release?

## 2. Severity × Player Impact Priority Matrix
| Severity | Player Impact | Typical Priority | Action |
| --- | --- | --- | --- |
| **High** | **High** | **P0 — Blocker** | Fix before release (e.g., progression lock, save corruption, launch crash) |
| **High** | **Low** | **P1 — Major** | Fix soon; ship patch if rare edge case blocks RC |
| **Low** | **High** | **P1/P2 — Assess** | Review & escalate (e.g., wrong store price, broken tutorial prompt, matchmaking stall) |
| **Low** | **Low** | **P3 — Polish** | Fix when capacity allows (e.g., rare menu text misalignment) |

### Additional Triage Lenses
- **Player-centric:** Escalate defects in onboarding, tutorials, login/first-save, and first rewards — early friction causes immediate player churn.
- **Risk-based:** `Probability × Damage` workflow for multiplayer sync, save schemas, and economy duplication exploits.
- **LiveOps urgency:** Post-launch outages switch to fast hotfix triage: **QA flags → Production sets scope → LiveOps controls staged rollout & rollback**.

## 3. High-Quality Bug Report Checklist
1. Build version / commit hash + platform / OS / GPU driver / resolution.
2. Concise title (`[System] Actual vs. Expected`).
3. Deterministic reproduction steps + **repro rate** (e.g., `5/5`, `1/10`).
4. Expected vs. Actual behavior.
5. Evidence: screenshot, short video, crash dump/log, or seed/save file.

## 4. Compatibility Tester Matrix
Continuously verify across:
- **Hardware tiers:** Minimum spec, mid-range, high-end (especially GPU VRAM & CPU thread counts).
- **OS / GPU drivers:** Windows/Linux/macOS versions + NVIDIA / AMD / Intel / software renderers (`llvmpipe` for headless only).
- **Display & aspect ratios:** `16:9`, `16:10`, `21:9`, `720p/1080p/1440p/4K`, fullscreen/borderless/windowed, DPI scaling.
- **Peripherals:** Keyboard/mouse (non-US layouts!), Xbox/PlayStation controllers, hot-plugging, speakers vs. headphones.
- **Indirect long-session issues:** Memory leaks, shader compile hitches, audio desync, thermal throttling, battery drain.
