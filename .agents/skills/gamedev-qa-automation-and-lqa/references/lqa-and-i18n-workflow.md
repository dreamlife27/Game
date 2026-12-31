# Localization QA (LQA) & i18n Workflow

*Primary source: IGDA — "How to Get the Most from LQA – What It Is and Best Practices" (https://igda.org/news-archive/how-to-get-the-most-from-lqa-what-it-is-and-best-practices/).*

## 1. Clear Role Separation (IGDA Rule)
- **Translators translate, editors edit, LQA testers test.**
- LQA runs **in-game, in-context** *after* TEP (Translation, Editing, Proofreading). Translators usually work blind without a running build, so linguistic bugs always emerge once text hits real UI, audio, and scenes.
- Route suggested linguistic edits back through the **lead translator/editor** of that language (they hold full story/character context) before locking fixes.

## 2. What LQA Actually Checks
- Grammar, natural flow, characterization, and glossary consistency *in context* (e.g., wrong gender/formality or mismatched speaker).
- UI truncation, overlap, dynamic variable ordering (`{0} {1}`), line breaks, and text inside baked graphics/textures.
- **Unicode & font coverage:** Verify glyph completeness for target scripts — including **Turkish diacritics (`ç, ğ, ı, İ, ö, ş, ü`)**, Polish diacritics, CJK variants (don't mix Simplified Chinese fonts for Traditional Chinese!), and RTL scripts.
- **Locale pitfalls:** Regional variants matter (`es-ES` ≠ `es-MX`, `en-US` ≠ `en-GB`, `fr-FR` ≠ `fr-CA`). Also watch **Turkish `I`/`i` case-folding** bugs in code (`tolower`/`toupper`!).
- **Cultural & TRC checks:** Offensive/sensitive imagery, gestures, symbols, ratings, and platform-mandated terminology (controller button names, save warnings).

## 3. Schedule, Freeze & Developer Prep Checklist
- **String freeze:** QA and lock the *source* language before target LQA begins. Last-minute edits force cascading re-translations and regressions across *every* language; mark any mid-LQA changes explicitly `"to be checked"`.
- **Time estimation rule of thumb:** `1 round ≈ (full playthrough time × 2) + buffer` (e.g., 10 h game → `20 h + 4–5 h` buffer per round), plus familiarization time and multiple fix-regression rounds.
- **Timing relative to main QA:** Run LQA **parallel with mid-to-late QA** (when builds are stable enough not to crash, yet early enough to fix UI/asset/text bugs before Gold).
- **Mandatory dev handoff kit:**
  1. Working build/ROM delivered *days ahead* of LQA kickoff.
  2. Complete string table with **unique String IDs**, source text, translated text, and **trigger path/location**.
  3. **Debug command / cheat guide** to jump to chapters, items, popups, and rare error notifications.
  4. Story/chapter breakdown and character glossary.
  5. Shared bug tracker workflow (fixed / waived / build number for regression) — never manual copy-paste into source code.
  6. Credit individual LQA testers, not only the vendor agency.

## 4. i18n Pre-Production Check
Externalize all user-facing strings early, size UI boxes for **+30–40% text expansion**, avoid concatenating translated sentence fragments, and run **pseudo-localization** (`[!!! ÇŞĞÜÖİ ___ !!!]`) before sending a single word to translators.
