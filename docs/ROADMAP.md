# Development roadmap

## Milestone 0 — Android prototype (current)
- [x] Public repository and Android project skeleton
- [x] Kotlin activity and OpenGL ES 3 surface
- [x] JNI bridge to C++ renderer
- [x] Touch HUD actions and basic arena test scene
- [ ] Run CI and fix any Android build failures
- [ ] Replace prototype silhouettes with proper 3D meshes

## Milestone 1 — Playable knight
- Third-person camera and orbit/lock-on behavior
- GLB character import and skeletal animation
- Movement, acceleration, dodge roll, attack recovery, hit reactions
- Stamina and health state machine
- Mobile joystick and configurable action buttons

## Milestone 2 — First boss encounter
- Varkhan, the Executioner: original model, rig, animation set, and audio
- Boss state machine: idle, telegraph, attack, recovery, stagger, phase transition, death
- Hitboxes/hurtboxes, damage windows, poise, and readable telegraphs
- Fortress arena with collision and navigation bounds
- Victory/defeat flow and rewards

## Milestone 3 — RPG foundation
- Save/load and versioned local save format
- XP, levels, vitality, strength, endurance, agility, arcane, defense
- Equipment slots, weapon stats, upgrade materials, relic modifiers
- Skill trees: Warrior, Assassin, Arcane

## Milestone 4 — Content expansion
- Malgrath and the corrupted cathedral
- Azrakar and the volcanic abyss
- Additional weapons, armor sets, enemies, and optional challenges

## Milestone 5 — Production quality
- Graphics presets (Medium / High / Extreme)
- Performance profiling on low-, mid-, and high-tier Android devices
- Audio mix, accessibility, localization, QA, and signed release build

## Acceptance rules
A milestone is complete only when its systems compile, can be exercised in the app, and have repeatable tests or a documented manual QA checklist. Planned systems must not be described as implemented until verified.
