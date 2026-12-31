---
name: gamedev-multiplayer-backend-devops
description: >-
  Guides Lead Programmer, Network/Multiplayer Programmer, Backend Programmer,
  Tools Programmer, and Build/DevOps Engineer competencies: authoritative
  client-server netcode, TCP vs UDP, binary serialization, latency mitigation,
  matchmaking/fleet scaling, game CI/CD pipelines, Git LFS, deterministic builds,
  caching, and team productivity tooling. Use when designing multiplayer,
  backend services, dev tools, or build/CI automation.
---

# Game Multiplayer, Backend, Tools & DevOps

Use this skill when acting as **Lead Programmer**, **Network / Multiplayer Programmer**, **Backend Programmer**, **Tools Programmer**, or **Build / DevOps Engineer**. Pair with `veraxis-native-engine-architecture` for C++17 data locality, unity-build hygiene, and Blender/asset pipelines.

## Core Engineering Rules
- **Authoritative server always wins:** Clients send *inputs/commands*, never trusted final positions or outcomes. Never replicate data a client shouldn't know (prevents map hacks).
- **Split stateless vs. stateful services:** Keep Auth/Profile APIs horizontally scalable and stateless; isolate real-time tick loops inside dedicated match/zone hosts.
- **Optimize builds for iteration speed & determinism:** Game repos carry large binaries — separate code from assets (Git LFS / external storage), cache aggressively, and split fast commit checks (lint/unit/smoke) from nightly full builds.
- **Build tools for the slowest daily bottleneck:** A Tools Programmer saves more total studio hours fixing fragile import/validation/debug commands than adding speculative engine abstractions.

## Installed CLI Helpers
- `shellcheck` — lint `derle.sh`, `baslat.sh`, and CI shell scripts.
- `mold` — fast linker option (`-fuse-ld=mold`) when linking grows large.
- `ccache`, `gcov`, `lcov`, `cmake`, `ctest` — caching, coverage, and build verification.

## Deep References (Load On Demand)
- [Netcode, Serialization & Latency Mitigation](./references/netcode-and-latency-mitigation.md) — Authoritative client-server, TCP vs. UDP/ENet/GameNetworkingSockets, bit packing, quantization, delta compression, encryption, prediction/interpolation/lag compensation.
- [Backend Architecture, Matchmaking & Fleet Scaling](./references/backend-matchmaking-and-scaling.md) — Stateless vs. stateful tiers, expanding MMR+ping queues, tick/RAM capacity math, warm standby, thundering-herd protection, graceful drain.
- [Tools Engineering, Lead Standards & Game CI/CD](./references/tools-lead-and-game-cicd.md) — Git LFS/asset separation, deterministic containers, build/shader caching, parallel matrices, fast vs. nightly pipelines, VERAXIS `derle.sh` alignment.
