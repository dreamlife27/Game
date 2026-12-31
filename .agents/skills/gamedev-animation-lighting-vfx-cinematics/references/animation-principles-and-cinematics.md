# 12 Animation Principles & Cinematic Grammar

*Primary sources: Adobe — "12 Principles of Animation" (Ollie Johnston & Frank Thomas, *The Illusion of Life*) (https://www.adobe.com/creativecloud/animation/discover/principles-of-animation.html); Adobe — "What Is the 180-Degree Rule in Filmmaking" (https://www.adobe.com/creativecloud/video/discover/what-is-the-180-degree-rule.html).*

## 1. The 12 Principles of Animation Applied to Games

| # | Principle | Practical 3D / 2D Game Application |
| --- | --- | --- |
| 1 | **Squash & Stretch** | Conveys weight and flexibility while **preserving volume** (stretch Y → compress XZ). Subtle for realism; bold for stylized impacts/jumps. |
| 2 | **Anticipation** | Telegraph before action (wind-up, crouch, draw weapon). Crucial for combat readability and parry/dodge timing. |
| 3 | **Staging** | Frame camera, lighting, and pose so the player's eye hits the *one* most important action without background clutter. |
| 4 | **Straight Ahead & Pose to Pose** | *Pose to pose*: lock key storytelling/attack poses first, then breakdowns/in-betweens. *Straight ahead*: organic fluid FX/cloth/secondary motion. |
| 5 | **Follow Through & Overlapping Action** | Hair, capes, weapons, and extremities keep moving briefly after the torso stops and arrive at staggered rates. |
| 6 | **Ease In, Ease Out** | Accelerate out of rest and decelerate into stops (curves/tangents) instead of robotic linear motion. |
| 7 | **Arcs** | Limbs, swings, and projectiles move along curved arcs; avoid stiff straight-line interpolation. Fast swings may use *smear* frames/trails. |
| 8 | **Secondary Action** | Supporting gestures (breathing chest, arm swing while running, grip shift) enriching the main action without stealing focus. |
| 9 | **Timing** | Frame count defines **mass and force**: light/snappy = fewer frames; heavy/colossal = more frames with clear holds. |
| 10 | **Exaggeration** | Push poses/reactions slightly past literal reality so motion reads crisply at gameplay camera distances without feeling dull. |
| 11 | **Solid Drawing** | Maintain perceived 3D weight, balance, center of mass, and silhouette clarity. **Avoid "twinning"** (perfectly mirrored left/right limbs look lifeless). |
| 12 | **Appeal** | Charismatic silhouettes, clear character posture, and readable emotional intent (both heroes and villains). |

### Game-Specific Animator Checklist
- **Responsiveness vs. realism:** Player-controlled locomotion and attack startups often trim realistic anticipation frames (or allow early cancel windows) so controls feel crisp while enemy attacks keep fuller telegraphs.
- **Root motion vs. in-place:** Document clearly which clips drive capsule displacement vs. code-driven velocity to prevent foot sliding.
- **Verify against gameplay camera:** Always review combat and idle loops at actual play distance and speed, not just close-up turntable views.

---

## 2. Cinematic Camera Grammar (Cutscenes & Dialogue)

### The 180-Degree Rule (Line of Action)
- Draw an imaginary straight line connecting two interacting subjects (e.g., player and NPC in dialogue, or hero and boss).
- **Hold the line:** Keep all camera setups/cuts (over-the-shoulder, close-ups, reverse angles) on **one side** of that axis so characters remain consistently left/right on screen and spatial continuity stays effortless.
- **Break the line intentionally only when motivated:** Crossing the line disorients viewers — reserve it for jarring battles, psychological shifts, or deliberate power reversals.

### Shot Planning & Continuity Discipline
- **Scout camera clearance early:** In 3D environments, verify walls, arches, pillars, and props won't block wide shots or over-the-shoulder setups (avoid camera clipping or overlapping spawn rings).
- **Shot list & beats:** Define scene start, turning point, and exit shot before animating cameras so gameplay-to-cutscene handoffs feel seamless.
- **Organize takes/metadata:** Structure cutscene clips consistently (`Scene/Character_A`, `Scene/Character_B`, numbered takes + brief metadata tags) so revisions and LQA fixes stay traceable.
- **Lighting & staging continuity:** Align camera direction with motivated scene key/rim lights so subjects stay separated from backgrounds during cuts.
