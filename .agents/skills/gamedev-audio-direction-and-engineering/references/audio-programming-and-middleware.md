# Audio Programming, Threading & Middleware

*Primary sources: A Sound Effect — "Demystifying Game Audio Mixing" (https://www.asoundeffect.com/game-audio-mixing-demystified/); VoiceEditSuite — "Voice Over for Non-Linear Game Dialogue" (https://voiceeditsuite.com/blog/nonlinear-dialogue-voice-over-video-games); Tim Reichert — "Your Game Is Too Loud!" (https://tim-reichert.com/your-game-is-too-loud/).*

## 1. Real-Time Audio Engine Architecture
- **Separate, lock-free audio thread:** Audio callbacks have strict hard deadlines (a few milliseconds per buffer). Never perform mutex locks, heap allocations, disk I/O, or logging inside the audio render callback — use lock-free ring buffers / command queues from the game thread.
- **Sample-rate & format hygiene:** Standardize runtime mix rate (typically `48 kHz`), resample assets offline or cleanly at load time, and balance memory vs. CPU (short SFX decompressed in RAM; long music/ambience streamed from disk).
- **Voice limiting & priority ladder:** Cap simultaneous hardware/software voices. Always rank:
  1. Player actions, UI feedback, and critical combat telegraphs/VO
  2. Nearby enemy impacts & footsteps
  3. Mid-range ambience & secondary props
  4. Distant background tails (culled or virtualized first)
- **3D Spatialization & depth:** One active listener (usually camera or player-head blend). Attenuate amplitude by distance *and* apply gentle high-frequency low-pass filtering over distance + pre-/post-fader reverb sends so sounds sit naturally inside rooms, caves, or open valleys.
- **Endpoint testing:** Always validate mixes on headphones, laptop/TV speakers, and mono downmixes — phase cancellation and muddy bass hide on studio monitors.

## 2. Middleware Mental Models (Wwise vs. FMOD vs. Native C++)

| System | Organization Model | Strength | Native C++ / SDL2 / OpenAL Equivalent |
| --- | --- | --- | --- |
| **Wwise** | Switches, states, RTPCs, and hierarchical containers (random/sequence) | Large systemic games with hundreds of parameter combinations | Event ID → struct of variants, surface switch table, cooldown/pitch jitter |
| **FMOD** | Timeline-driven DAW-style events with automated parameters | Smooth transitions, interactive music stems, fast designer iteration | Stem layers with crossfade envelopes synced to combat/tension state |

- **Essential anti-repetition features:** Every repeated SFX/bark container should support **random variant selection (no-repeat shuffle)**, subtle **pitch (`±3–8%`) and volume (`±1–2 dB`) variation**, and **minimum re-trigger cooldown**.
- **Interactive music (Composer + Audio Programmer):** Favor layered stems (percussion/drone/melody unlocked by combat tension) and beat/bar-aligned transition quantizing rather than abrupt start/stop loops. For VERAXIS, keep the **kam drum** pulse phase-locked to combat/ritual resonance windows.

## 3. Quick CLI Audio Inspection (`sox` / `sndfile-info` / `ffmpeg`)
```bash
# Inspect sample rate, channels, bit depth, duration
sndfile-info asset.wav

# Peak, RMS, DC offset, clipping check
sox asset.wav -n stat

# Integrated LUFS / True Peak measurement (EBU R128)
ffmpeg -i asset.wav -af ebur128=peak=true -f null -
```
