# BOSS-SLAYER

Dark-fantasy 3D action RPG for Android. Original setting and characters; inspired by the deliberate combat rhythm of Soulslike games.

## Current development status

This repository is the **initial Android native prototype**, not a finished game. The first milestone is a bootable Android app with an OpenGL ES 3 rendering surface, touch controls, and a small combat test scene. Character models, skeletal animation, full 3D arenas, boss AI, save data, and the complete RPG systems are planned milestones and are not represented as finished.

## Player and design pillars

- Protagonist: customizable male human knight in medieval armor.
- Difficulty: Normal, with readable boss telegraphs and meaningful stamina management.
- Combat: light/heavy attacks, dodge, guard/parry, and powers.
- Structure: one distinct arena per boss.
- Progression: levels, attributes, weapons, armor, relics, and skill trees.
- Offline-first single-player Android game.

## Technology

- Kotlin Android application shell
- C++ gameplay/rendering core through JNI
- OpenGL ES 3.0
- CMake and Gradle
- GLB/glTF asset pipeline planned for a later milestone
- GitHub Actions Android debug APK build

No Unity, Unreal Engine, or Godot is used.

## Build

Open the project in Android Studio with Android SDK 35, NDK 27.0.12077973, and CMake 3.22.1 installed. Then run the app configuration.

Command line (with Gradle 8.9 installed):

```bash
gradle :app:assembleDebug
```

APK output: `app/build/outputs/apk/debug/app-debug.apk`.

## Controls in the prototype

- Attack: test attack action
- Dodge: evade action
- Power: special attack action
- Guard: defensive action

The current scene is a rendering and input prototype. These controls will be connected to the full combat state machine in subsequent milestones.

## Project structure

- `app/`: Android app, activity, and OpenGL surface
- `engine/`: planned reusable C++ engine modules
- `gameplay/`: planned combat, player, boss, and progression modules
- `assets/`: future licensed/original game assets
- `docs/`: design and implementation roadmap
- `.github/workflows/`: automated Android build

## License

All original game code in this repository is provided under the MIT License. Third-party assets and libraries retain their own licenses; no third-party game assets are included yet.
