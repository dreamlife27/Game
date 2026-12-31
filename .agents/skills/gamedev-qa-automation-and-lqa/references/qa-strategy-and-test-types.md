# QA Strategy, Test Types & Automation

*Primary source: Unity — "Game Development Testing and QA Best Practices" (https://unity.com/how-to/testing-and-quality-assurance-tips-unity-projects).*

## 1. Test Pyramid for Games
| Test Type | What It Validates | Manual vs. Auto | Notes |
| --- | --- | --- | --- |
| **Smoke Test** | Launches, loads main scene, reaches core loop cleanly | **Automated** (every build) | Fast gate saving hours of wasted QA time |
| **Unit Test** | Isolated math, damage formulas, CRC, inventory/economy rules | **Automated** | TDD fits deterministic systems, less suited to early fun-prototyping |
| **Integration Test** | Cross-system flows (input → projectile → kill → XP → save) | **Automated** | Command Pattern / deterministic seeds make input replay clean |
| **Regression Test** | Fixed bugs stay fixed; updates don't break existing flows | **Automated** (priority) | Cost grows with game size — critical for live/expanding titles |
| **Functional Test** | Matches design spec (*"when this, then that"*) | Both (**black-box** & **white-box**) | Turn every feature requirement into checkable acceptance criteria |
| **Performance Test** | **Load** (heavy work), **Stress** (spikes), **Endurance/Soak** (long runs for leaks) | **Automated + Profiler** | Also watch battery/thermal throttling on portable targets |
| **Playtesting / A/B** | Fun, clarity, onboarding, balance variant engagement | Human + telemetry | Control vs. experimental cohorts for tuning decisions |

## 2. Automation QA Engineer Practices
- **Isolate logic from rendering** where possible so headless tests run in seconds inside CI.
- **Measure test coverage honestly (`gcov`/`lcov`):** Line coverage spots untested branches (e.g., error/save-corruption paths), though it doesn't guarantee every state combination is exercised.
- **Crash reporting & deduplication:** Capture build hash, OS/GPU, callstack, registers, and game state; group identical root causes automatically so engineers fix highest-frequency crashes first.
- **Own every automated test:** Flaky or unowned tests quickly become ignored noise — triage failures immediately or quarantine with an owner.

## 3. Native C++ Coverage Quick Command (When Needed)
```bash
# Compile test target with --coverage, run tests, then generate report:
lcov --capture --directory . --output-file coverage.info
genhtml coverage.info --output-directory coverage_html
```
*(Keep coverage artifacts out of Git!)*
