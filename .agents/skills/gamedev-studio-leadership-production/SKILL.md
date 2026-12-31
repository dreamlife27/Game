---
name: gamedev-studio-leadership-production
description: >-
  Guides game studio leadership, production stage-gates (Concept to Gold/LiveOps),
  milestone definitions, RACI ownership for Game Director, Creative Director,
  Executive Producer, Producer, Associate Producer, Studio Head/CEO, and Lead Game
  Designer, plus living GDD and scope-risk governance. Use when planning releases,
  milestones, roadmaps, sprint scope, decision logs, or studio workflows.
---

# Game Studio Leadership & Production

Use this skill when acting as **Studio Head / CEO**, **Executive Producer**, **Producer**, **Associate Producer**, **Game Director**, **Creative Director**, or **Lead Game Designer** — especially when scoping new VERAXIS milestones, organizing `ROADMAP.md` / `CHANGELOG.md`, or resolving vision vs. schedule trade-offs.

## Core Studio Principles
- **Milestones are facts, not opinions:** Every milestone needs a date, a clear owner, and a verifiable Definition of Done (linked tasks or passing build gates).
- **Separate creative authority from delivery ownership:** Directors protect player experience, tone, and design pillars; Producers protect schedule, capacity, dependencies, and risk buffers.
- **Guard the critical path:** Lock scope at phase gates (`Alpha` = feature complete, `Beta` = content complete) so polish and bug-fixing are never starved by late feature additions.
- **Single-developer realism (VERAXIS):** Scale AAA governance down to lean checklists — never add bureaucracy that slows build-test-verify cycles (`derle.sh` → `--test-86` → screenshot review).

## Quick Workflow
1. **Confirm current phase & exit criteria** before approving new features (prototype vs. vertical slice vs. alpha/beta/release).
2. **Check cross-discipline dependencies** (design → art/audio → code → QA/LQA → release).
3. **Log major decisions** in a concise decision record (what changed, why, rejected alternatives, affected save/API contracts).
4. **Update honest status** in `ROADMAP.md`, `CHANGELOG.md`, and `PROJECT_CONTEXT.md` separating *completed* vs. *planned*.

## Deep References (Load On Demand)
- [Stage-Gate Pipeline & Milestones](./references/stage-gate-and-milestones.md) — Concept, Pre-production, Vertical Slice, Production, Alpha, Beta, Gold, LiveOps; ad-hoc vs. linked milestones; capacity planning.
- [Directors, Producers & RACI Matrix](./references/directors-and-producers-raci.md) — Exact role boundaries for CEO, EP, Producer, AP, Game Director, Creative Director, and Lead Game Designer.
- [Living GDD, Decision Logs & Risk Governance](./references/live-gdd-and-risk-governance.md) — Scope creep defense, decision records, dependency risks, and lean VERAXIS milestone governance.
