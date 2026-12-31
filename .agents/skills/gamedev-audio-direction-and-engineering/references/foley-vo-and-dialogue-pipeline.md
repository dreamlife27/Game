# Foley, Voice Acting & Non-Linear Dialogue Pipeline

*Primary sources: VoiceEditSuite — "Voice Over for Non-Linear Game Dialogue: Barks, Trees, and Session Logistics" (https://voiceeditsuite.com/blog/nonlinear-dialogue-voice-over-video-games); A Sound Effect — "Demystifying Game Audio Mixing" (https://www.asoundeffect.com/game-audio-mixing-demystified/).*

## 1. Two Shapes of Game Dialogue
| Type | Format & Recording Context | Primary Goal | Direction Style |
| --- | --- | --- | --- |
| **Dialogue Trees / Cutscenes** | Full scripted scenes; storyboard, previs, or clear context | Story, characterization, emotional arc | Nuanced, continuous pacing |
| **Combat / Reactive Barks** | Short automatic triggers (`alert`, `hit`, `death`, `taunt`, `spotted`); often recorded in **5–6 distinct variants** per idea | Gameplay clarity *first*, personality second | Hotter, punchier energy to cut through dense combat SFX/music |

*(Large-scale reference: titles like The Outer Worlds [~50K+ lines], Cyberpunk 2077 [~80K+ lines across 11 languages], and Starfield [~250K+ lines] show why strict database/ID workflows are mandatory.)*

## 2. Session Logistics & Dialogue Editing Pipeline
- **Single source of truth (immutable Line ID):** Key audio filenames, DAW markers, spreadsheets, engine tables, and localization strings off **unique Line IDs** — *never* page order. Never merge/split rows in the sheet without updating session IDs.
- **Accurate slating:** Voice actors slate the exact Line ID before reading so Dialogue Editors can split/reconcile hundreds of takes without manual guesswork.
- **Dual scripts & recording order:** Maintain an *actor script* (clean, readable, context cues) and a *director/engineer sheet* (IDs, triggers, variants, pronunciation). When possible, record emotional arcs in progression order and leave vocally exhausting or generic barks carefully paced.
- **Vocal safety (mandatory):** Sustained high-effort screaming, grunts, and shouted barks carry real physical strain risk. Break heavy 4-hour bark sessions into **two shorter 2-hour blocks** with frequent rest and hydration (aligned with SAG-AFTRA safety standards).
- **Character Bible:** Because branching lines are recorded out of order (often months apart), keep a concise character voice bible next to the booth (pitch/energy register, accent notes, pronunciation guide, reference approved takes).
- **Dialogue editing hygiene:** Remove mouth clicks/breaths cleanly (without sounding robotic), match room tone/noise floor across ADR pickups, normalize perceived loudness across lines, trim heads/tails tightly with micro-fades (zero clicks), and verify ducks on breathing loops when a voiced line fires.

## 3. Foley Artist Standards
- **Performance matched to physicality:** Record cloth rustle, leather creaks, armor clinks, footsteps, and object handling synced to character weight, tempo, and surface material (`stone`, `mud`, `wood`, `snow`, `water`, `basalt`).
- **Modular surface matrices:** Deliver clean isolated one-shots (`walk`, `run`, `land`, `pivot` × `surface` × `weight` × `4–8 variations`) free of background noise so Audio Programmers can randomize smoothly in engine.
- **Check in context:** Always audition edited Foley and VO layered over combat SFX and music, not only soloed on headphones.
