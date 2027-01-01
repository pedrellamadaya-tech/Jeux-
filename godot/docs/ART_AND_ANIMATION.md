# Art and animation pipeline

## Creature animation standard
Each creature uses an original sprite sheet with four horizontal animation rows:
1. Idle / breathing — 4 frames.
2. Walk — 4 frames.
3. Run — 4 frames.
4. Attack — 4 frames (the fourth row is reserved for recovery / return to idle).

The reusable `AnimatedCreature` node builds Godot `SpriteFrames` from an atlas texture and exposes:
- `set_motion(moving, sprinting)`
- `play_attack()`
- `set_facing(right)`

## First asset specification
- File: `godot/assets/creatures/lion_sheet.png`
- Frame grid: 4 columns × 4 rows.
- Frame size: 384 × 256 px (atlas: 1536 × 1024 px).
- Transparent background, consistent scale and anchor across all frames.
- Original Beastfront design only; no Fort Conquer extracted art.

## Current status
An original lion animation sheet has now been generated as a 4 × 4 sequence with transparent background. Its frames are 382 × 252 px and have been padded to the agreed 384 × 256 px atlas cells. The exported PNG is available in the current work session, but it has not yet been committed to GitHub; therefore it is not yet loadable by the Godot project. The controller maps row 1 to idle, row 2 to walk/run, and row 3 to attack. Row 4 is reserved for recovery. The battle scene still uses its earlier procedural placeholder drawings until the PNG is committed and the scene is wired to AnimatedCreature.
