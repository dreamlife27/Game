# Rhythm Audio Sync & Kam Drum Mechanics

> Grounded in adaptive audio timing practices and VERAXIS's [age84_combat.hpp](../../../src/age84_combat.hpp) (`interval() = 60.f / Raid24::s.tempo`, `±23%` timing window).

## 1. Never Trust Frame `dt` Alone for Beat Clocks
Accumulating frame delta (`ritualClock += dt`) drifts relative to audio hardware buffers over minutes of combat (and drifts violently under low FPS or software GL).
- **Best practice**: Anchor beat phase to the **audio playback sample cursor** (frames played / sample rate) when audio device is active; fall back to monotonic high-res clock only in `--sessiz` / headless test mode.
- **Visual cue compensation**: Render the incoming beat marker slightly early/interpolated from the sample clock and apply a configurable audio-offset constant (ms) for speakers vs Bluetooth headphones.

## 2. Perceptual Accent Cues (Accessible to Non-Musicians)
Research on rhythmic beat perception shows novices rely strongly on **intensity accents** and **clear visual pulses**, whereas trained players use temporal grouping:
- Combine **3 channels** for each kam drum beat:
  1. Distinct pitch/timbre sample (1=Center/Shield, 2=Rim/Weaken, 3=Low/AoE, 4=Summon).
  2. Diegetic world ring pulsing around the player (not only a tiny HUD bar).
  3. Subtle hit-feedback delta: "Perfect" (`±10%` → extra charge/posture break) vs "Good" (`±23%`) vs "Miss" (dampened thud + broken streak, no harsh punishment stall).

## 3. Hybrid Combat Integration (V90)
Link rhythm combos multiplicatively to other systems (not isolated mini-games):
- **Drum + Melee**: On-beat heavy strike breaks boss posture faster.
- **Drum + Ağız Kopuzu**: Stunned/confused targets take amplified mental/spirit resonance damage.
- **Pact Synergy**: Respect `Spirit85` costs (each beat adds controlled resonance/loyalty delta — risk vs reward near Kara Duvar).
- **Anti-frustration**: Allow dodging *without* resetting drum combo if player returns on the next valid beat (`graceBeat`).
