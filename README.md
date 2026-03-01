# HeroQuest — Tactical Dungeon Crawler Engine
A C-based, grid-driven game engine designed for procedural turn-based combat, hero progression, and tactical monster AI in a classic tabletop-inspired digital environment.


## Overview

HeroQuest is a comprehensive terminal-based dungeon crawler engine engineered to simulate high-stakes tactical combat. Leveraging a flexible grid architecture, the system manages complex interactions between multiple hero classes and procedurally generated monsters. Every aspect of the game—from life-point calculations and movement constraints to specialized attack patterns—is handled through a robust, memory-efficient C implementation.


### Tactical Combat & Hero Classes
Specialized hero archetypes: Barbarian, Dwarf, Elf, and Wizard
Class-specific attack/defense dice logic and targeting parameters
Real-time life-point tracking and level-up progression systems
Multi-hero support for cooperative-style dungeon runs

### Adversarial AI (Zargon)
Automated "Zargon" turn logic for computer-controlled monsters
AI-driven movement and targeting for adaptive challenge
Difficulty-scaled monster stats and encounter density per room
Configurable difficulty modes: Easy, Medium, and Hard

### Dungeon Grid & Environment
Dynamic 2D grid architecture with coordinate-based movement
Environment management for walls, empty spaces, and furniture
Robust collision detection and movement validation engine
Level-based scaling with increasing complexity and monster strength

### Core Engine Systems
State-driven game loop for turn management (Player vs. AI)
Memory-safe board initialization and destruction protocols
Input processing for tactical commands (Move, Attack, etc.)
Probability-based combat resolution using dice roll simulations

### Backend & Logic
C (Standard) -> Core game engine and logic
Structured Memory -> Pointers and nested structures for game state
`math.h` -> Combat and movement probability calculations
`time.h` -> Seed-based randomization for dice rolls and spawns

### UI & Interaction
Terminal-based grid rendering with coordinate mapping
Real-time status HUD for hero stats and encounter feedback
Flexible command interface for in-game actions
