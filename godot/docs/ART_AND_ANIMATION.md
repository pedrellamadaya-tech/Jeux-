# Art and animation pipeline

## Creature animation standard
Each creature uses an original sprite sheet with four horizontal animation rows:
1. Idle / breathing — 4 frames.
2. Walk — 4 frames.
3. Run — 4 frames.
4. Attack — 4 frames.

The reusable `AnimatedCreature` node builds Godot `SpriteFrames` from an atlas texture and exposes:
- `set_motion(moving, sprinting)`
- `play_attack()`
- `set_facing(right)`

## First asset specification
- File: `godot/assets/creatures/lion_sheet.png`
- Frame grid: 4 columns × 4 rows.
- Target frame size: 384 × 270 px.
- Transparent background, consistent scale and anchor across all frames.
- Original Beastfront design only; no Fort Conquer extracted art.

## Current status
The animation controller is committed, but the production sprite-sheet PNG has not yet been imported into the repository. Until the asset exists, the controller intentionally warns and does not pretend to display sprite animation. The current battle scene still contains its earlier procedural placeholder creature drawings.
