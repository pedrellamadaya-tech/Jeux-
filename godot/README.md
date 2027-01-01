# Beastfront — Godot Android

Beastfront is being rebuilt as a native 2D strategy game using Godot 4 and GDScript. Android is the primary target.

## Open the project
1. Install Godot 4 (standard build).
2. Open the project file: `godot/project.godot`.
3. Run the main scene.

## Current foundation
- Native Godot project and main battle scene.
- Landscape 1280×720 viewport with canvas scaling.
- Procedural desert battlefield and two fortress placeholders.
- Four prototype creature classes, autonomous movement, targeting, melee/ranged attack feedback, health and energy HUD.
- Touch input to deploy selected creature cards.

## Important status
This is an engine foundation/prototype, not a finished game. The current creature and fortress art is procedural placeholder drawing. Replace it with original sprite sheets, skeletal/frame animations, polished environments, sound, progression and persistent save data before calling it production-ready.

## Android export
Configure Android export templates, OpenJDK and Android SDK in Godot Editor. Follow the official Godot Android export guide: https://docs.godotengine.org/en/stable/tutorials/export/exporting_for_android.html
