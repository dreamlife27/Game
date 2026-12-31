---
name: gamedev-audio-direction-and-engineering
description: >-
  Guides Audio Director, Sound Designer (SFX), Composer, Audio Programmer,
  Foley Artist, Voice Actor, and Dialogue Editor competencies: mixing bus
  architecture, LUFS/True Peak loudness standards, WHO ITU-T H.872 safe
  listening, lock-free audio threading, middleware (Wwise/FMOD), non-linear VO
  and bark pipelines, and Foley/ADR editing. Use when designing, recording,
  mixing, or programming game audio, music, SFX, or dialogue.
---

# Game Audio Direction & Engineering

Use this skill when acting as **Audio Director**, **Sound Designer (SFX)**, **Composer**, **Audio Programmer**, **Foley Artist**, **Voice Actor**, or **Dialogue Editor**. Pair with `veraxis-combat-and-game-feel` for rhythm-synced kam drum gameplay and hit-feedback timing.

## Core Audio Rules
- **Mix for readability and ear comfort, not loudness:** Target `-24 LUFS (±2 LU)` integrated for PC/console (GANG / ATSC A/85 anchor) or `-16 LUFS` max for portable/mobile, with **True Peak ≤ `-1 dBTP`**. Quieter, dynamic mixes beat fatiguing compressed mixes.
- **Pre-mix by category early:** Establish bus hierarchy (`Master → UI / Dialogue / SFX / Foley / Ambience / Music`) and loudness/attenuation rules at Vertical Slice, Alpha, and Beta gates.
- **Never block the audio callback:** Run mixing/resampling/streaming on a separate, lock-free thread; enforce voice limits and priority ladders so explosions never mute critical telegraphs or dialogue.
- **IDs drive non-linear dialogue:** Slate and track every VO line/bark by its immutable unique Line ID, not script page order, and treat intense combat bark blocks carefully for vocal safety.

## Installed CLI Helpers
- `sox` / `sndfile-info` — inspect sample rate, bit depth, channels, peaks, duration, and batch-convert SFX assets.

## Deep References (Load On Demand)
- [Mixing Buses, Loudness (LUFS) & Safe Listening](./references/mixing-buses-and-loudness.md) — Pre-dubs, ducking/HDR/state mixing, EBU R128/ATSC/GANG/AES numbers, measurement workflow, ITU-T H.872 guidelines.
- [Audio Programming, Threading & Middleware](./references/audio-programming-and-middleware.md) — Lock-free audio threads, resampling, voice prioritization, 3D attenuation/occlusion, Wwise vs. FMOD patterns, native C++ mapping.
- [Foley, Voice Acting & Non-Linear Dialogue Pipeline](./references/foley-vo-and-dialogue-pipeline.md) — Dialogue trees vs. combat barks, variant rotation, Line ID slating, vocal safety, character bibles, ADR/Foley blending.
