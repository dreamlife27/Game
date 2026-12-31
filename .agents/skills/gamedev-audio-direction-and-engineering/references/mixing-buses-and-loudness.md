# Mixing Buses, Loudness (LUFS) & Safe Listening

*Primary sources: A Sound Effect (Alex Riviere) — "Demystifying Game Audio Mixing" (https://www.asoundeffect.com/game-audio-mixing-demystified/); Tim Reichert — "Your Game Is Too Loud!" (https://tim-reichert.com/your-game-is-too-loud/), citing EBU R128, ATSC A/85, GANG IESD v03.02, AES TD1004, and WHO/ITU-T H.872.*

## 1. Game Mixing vs. Film Mixing
- **Goal #1 — Readability:** Players must hear gameplay-critical cues (attack telegraphs, dialogue, UI confirmations) clearly over ambience and music to make timely decisions.
- **Goal #2 — Emotional intent:** Dynamic contrast serves narrative pacing, tension, and release.
- **Pre-mix ("pre-dubs") continuously:** Because game states are systemic, assign a **mix owner** early to define loudness, panning, EQ, attenuation, dynamics, and acoustic sends per sound category (`UI`, `Dialogue`, `High-SPL Impacts`, `Player Foley`, `Ambience Beds`, `Music`). Perform dedicated creative mix passes before Vertical Slice, Alpha, Beta, and Gold gates.
- **Real-time prioritization:** Use **side-chain ducking** (lower music/ambience under dialogue or key cues), **HDR (High Dynamic Range) virtual mixing**, and **state-based mix snapshots** (exploration vs. combat vs. cutscene vs. pause).

## 2. Industry Loudness & Peak Standards (LUFS / dBTP)
*(LUFS / LKFS is negative — `-24 LUFS` is quieter than `-14 LUFS`.)*

| Target / Standard | Integrated Loudness | Peak Limit | Notes |
| --- | --- | --- | --- |
| **GANG / Sony / MS / Nintendo (Console & PC)** | **`-24 LUFS` (`±2 LU` grace)** | **`-1 dBTP`** | Matches Crytek `-23 LUFS` ear-fatigue guidance |
| **EBU R128 (EU Broadcast)** | `-23 LUFS` (full program) | `-1 dBTP` | Full playthrough average model |
| **ATSC A/85 (US Broadcast)** | `-24 LUFS` (anchor element) | — | Anchor = dialogue (or music if unvoiced) |
| **GANG / AES (Portable & Mobile)** | **`-16 LUFS` max** | **`-1 dBTP`** | Do *not* go louder; LRA target `10–15 LU` |

*Reference spread from measured commercial titles:* Bioshock Infinite `-11.8 LUFS`, Portal 2 `-14.9 LUFS`, Tomb Raider `-16.7 LUFS`, Arkham City `-17.1 LUFS`, Borderlands 2 `-19.6 LUFS`, GTA IV `-20.6 LUFS`, Dishonored `-23.1 LUFS`, Skyrim `-26.0 LUFS`.

### Measuring & Adjusting Loudness
1. Balance individual assets first (dialogue intelligible, SFX never accidental jumpscares).
2. Measure at least **30 min – 2 hours** of representative gameplay (quiet + loud ratios) with a LUFS meter (e.g., Youlean Loudness Meter 2, or offline checks via `ffmpeg -af ebur128` / `sox --stat`).
3. Consider defaulting volume sliders to `50–75%` so players retain headroom to turn volume *up* cleanly.
4. Shift assets uniformly: lowering all assets by `1 dB` lowers integrated loudness by `~1 LUFS` (if no limiter/compressor alters gain).
5. If True Peak exceeds `-1 dBTP` due to stacked SFX + music + VO, attenuate offending assets or tame peaks cleanly with limiting/compression — never normalize individual raw SFX to `0 dBFS` before lossy compression (MP3/OGG overshoot can push peaks past `0 dB`).

## 3. WHO / ITU-T H.872 Safe Listening Features
- Separate volume sliders (`Master`, `Music`, `SFX`, `Dialogue`, `Ambience`).
- Optional initial sound/volume calibration *before* loud logo stings play.
- Toggle to suppress ringing/tinnitus-inducing high-pitched effects.
- Reduce audio energy during non-interactive pauses/menus.
- **Subtitles enabled by default.**
- EQ preset options softening harsh mid/high frequencies + one-click safe-listening bundle.
- Automatic `≥ 3 dB` volume drop when switching from speakers to headphones (if OS doesn't handle it separately).
- Any listening-behavior telemetry must be **opt-in only**.
