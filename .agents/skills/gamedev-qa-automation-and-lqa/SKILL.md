---
name: gamedev-qa-automation-and-lqa
description: >-
  Guides QA Lead, QA Tester, Automation QA Engineer, Compatibility Tester, and
  Localization QA (LQA) competencies: test planning, smoke/regression/soak/load
  testing, severity vs. player-impact triage matrices, device compatibility
  matrices, crash deduplication, IGDA LQA workflows, string freeze, Unicode/font
  checks, and i18n. Use when writing test plans, triaging bugs, automating tests,
  or checking localization quality.
---

# Game QA, Automation, Compatibility & LQA

Use this skill when acting as **QA Lead**, **QA Tester**, **Automation QA Engineer**, **Compatibility Tester**, or **Localization QA (LQA)**. Pair with `gamedev-multiplayer-backend-devops` for CI/CD test gates and `gamedev-studio-leadership-production` for release sign-off criteria.

## Core QA Rules
- **QA starts in pre-production, not the final week:** Review specs early for ambiguous acceptance criteria (*"when this, then that"*), edge cases, and save/progression risks.
- **Automate the repetitive, explore with humans:** Automate smoke, unit, integration, regression, CRC/migration, and performance checks; reserve human QA for gameplay feel, exploits, UI clarity, and visual/audio bugs.
- **Triage by Severity × Player Impact (not gut feeling):** A low-severity payment/UI defect affecting every player outranks a high-severity corner-case crash almost nobody hits.
- **LQA ≠ translation ≠ QA:** Never ask translators to skip dedicated in-context LQA or leave source strings unlocked during LQA passes.

## VERAXIS Mandatory Regression Gates
- Build: `bash derle.sh`
- Shaders: `for f in shaders/*.vert shaders/*.frag; do glslangValidator "$f" || exit 1; done`
- Headless suite: `SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 bash baslat.sh --test-86 --hafif --sessiz` *(always note: Mesa `llvmpipe` verifies logic/shader compilation, NOT real GPU FPS)*.
- Every new version must test **new mechanic + negative case + save CRC + previous-version migration** without overwriting legacy saves.

## Deep References (Load On Demand)
- [QA Strategy, Test Types & Automation](./references/qa-strategy-and-test-types.md) — Unit, TDD, integration, regression, functional (black/white-box), smoke, load/stress/endurance, A/B testing, coverage (`gcov`/`lcov`), crash deduplication.
- [Bug Triage, Severity Matrices & Compatibility](./references/bug-triage-and-compatibility.md) — Severity × Impact grid, player-centric & risk-based triage, LiveOps hotfix escalation, bug report template, hardware/OS/GPU compatibility matrix.
- [Localization QA (LQA) & i18n Workflow](./references/lqa-and-i18n-workflow.md) — IGDA LQA standards, TEP vs. LQA separation, string freeze, Unicode/diacritics (Turkish `ğ,ı,İ,ö,ş,ü,ç`), TRC/cultural checks, debug guides, schedule formula (`playtime × 2 + buffer`).
