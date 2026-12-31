# Game Accessibility Guidelines & UX Checklist

> Primary source (verified): [Game Accessibility Guidelines — Full List](https://gameaccessibilityguidelines.com/full-list/) (industry studio/academic collaborative standard).

Prioritize **Basic** first (easy, highest reach), then **Intermediate**, then **Advanced** where scope permits.

## 1. Motor (Controls & Mobility)
- **Basic**: remappable controls; sensitivity slider; game speed option (if feasible); haptics toggle/slider; UI navigable with same input device as gameplay; large, well-spaced interactive controls.
- **Intermediate**: avoid mandatory hold-down buttons (offer toggle!); avoid button-mashing/QTEs; support windowed mode; don't require simultaneous drag/multi-key chords when single presses work; keep clickable targets stationary.
- **Advanced**: alternative non-timing paths (pause-friendly actions/skip option for strict timing gates like kam drum if desired).

## 2. Cognitive (Clarity & Memory)
- **Basic**: avoid flickering images/strobes (important for Kara Duvar glitch/rift shaders — keep `--parazitsiz` / safe mode!); player-paced dialogue text; interactive tutorials; simple clear language; readable default font size; fast start into play.
- **Intermediate**: highlight key terms; **autosave + manual save** with thumbnails; objective & control reminders during play; distinct icons/sounds for key events; separate volume sliders (**SFX / Speech / Music**); practice/sandbox mode; never communicate critical rules by text alone.
- **Advanced**: replayable narrative log (already aligned with VERAXIS `F10 Hikâye günlüğü`!); option to reduce background visual noise/gore.

## 3. Vision (Readability & Contrast)
- **Basic**: **high contrast** between UI/text and background; **never convey essential info by color alone** (pair yellow/red combat telegraphs with distinct *shapes, motion, and audio* for colorblind players!); adjustable/appropriate 3D FOV.
- **Intermediate**: keep urgent temporary indicators inside the player's eye-line; clear interactable signifiers; customizable crosshair/UI scale; option to reduce/disable intense motion/screen shake (VERAXIS already supports `Feel21::reduced`!).
- **Advanced**: font-size scaling; distinct audio cues per world landmark/event; screen-reader friendly menus.

## 4. Hearing (Audio Redundancy)
- **Basic**: subtitles for all important dialogue; **never convey critical gameplay cues by sound alone** (mirror attacks, footsteps, stealth alerts, and kam drum beats with crisp visual indicators!); separate SFX/Music/Speech volume controls.
- **Intermediate**: stereo/mono toggle; visual directional indicators for off-screen attacks/sounds; speaker name on subtitles; turn on captions before audio starts.

## 5. General & Playtesting Standards
- **Basic**: save/remember all accessibility settings; document accessibility options clearly; offer multiple difficulty tiers.
- **Intermediate**: allow difficulty changes mid-game; fine-tunable sliders; expose assist modes (aim assist, wider rhythm timing window); **include diverse playtesters** early.
- **VERAXIS Quick Wins**:
  - Pair V87 boss parry/unblockable colors with **icon/ring shape** differences (e.g., diamond pulse vs dashed expanding cross) so colorblind players read tells immediately.
  - Add a **Rhythm Assist** toggle (wider kam drum window) + **Reduced Rift Flash** toggle (already near `--parazitsiz` in `main.cpp`!).
