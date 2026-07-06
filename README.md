# HeroQuest

A turn-based dungeon-crawler game written in C, based on the HeroQuest board game. The player controls a party of heroes moving through a grid dungeon and fighting monsters controlled by the computer ("Zargon"). Built as a university project for a C / data structures course.

## Gameplay

- A grid board made of walls, furniture, and open squares
- Four hero types — Barbarian, Dwarf, Elf, and Wizard — each with its own health, movement range, and targeting rules
- Monsters placed through the dungeon, with health that scales by difficulty
- Three difficulty levels (Easy, Medium, Hard) that change how many monsters appear and how tough they are
- Turn-based play that alternates between the player and the computer
- Combat resolved with attack and defence dice rolls
- Progression to deeper levels as the dungeon is cleared

## Technical notes

- Written in standard C
- Uses a dynamically allocated 2D array for the board, and arrays of pointers for heroes and monsters
- Manual memory management, with dedicated create and free routines for each structure
- A command parser reads and acts on the player's input each turn

## Build and run

Compile with GCC:

```
gcc Heroquest.c -o heroquest -lm
```

Run:

```
./heroquest
```

## Files

- `Heroquest.c` — game logic
- `Heroquest.h` — data structures (board, hero, monster, game) and function declarations

## Authors

A two-person university project by Giorgos Krimitzakis and Giorgos Kritsidimas — University of the Peloponnese, Department of Informatics and Telecommunications.
