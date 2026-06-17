# Terminal Pong in C

![C](https://img.shields.io/badge/C-Programming-blue?logo=c)
![GCC](https://img.shields.io/badge/GCC-Compiler-darkgreen)
![Makefile](https://img.shields.io/badge/Build-Makefile-orange)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20WSL-lightgrey)


![Project Banner](./assets/project_banner.png)

---

## Overview

Terminal Pong is a classic implementation of the Pong game written in C.  
It runs entirely in the terminal using ASCII rendering and simulates the core mechanics of the original game in a simplified form.

The project demonstrates structured programming, state management, and game loop design in C without external graphical libraries.

---

## Features

- ASCII-based terminal rendering
- Two-player local gameplay
- Turn-based input system
- Score tracking system
- Collision detection
- Modular architecture using structs
- Clean Makefile build system

---

## Architecture

![Architecture](./assets/architecture_diagram.png)

The system is structured into:

- Input handling
- Game loop
- State update (ball, paddles, score)
- Collision detection
- Rendering system

---

## Gameplay

![Gameplay](./assets/gameplay_screenshot.png)

The game runs in a loop where:

1. Player inputs a command
2. Game state is updated
3. Ball movement is processed
4. Collisions are checked
5. Screen is re-rendered

---

## Build Instructions

### Compile the project

```bash
make
```

### Run the game

```bash
make run
```

### Clean build files

```bash
make clean
```

---

## Controls

| Key | Action |
|-----|--------|
| A | Move left paddle up |
| Z | Move left paddle down |
| K | Move right paddle up |
| M | Move right paddle down |
| Space | Skip turn |
| Q | Quit |

Note: Each input requires pressing Enter.

---

## Requirements

- GCC compiler
- Make
- Linux / WSL / macOS terminal

---

## License

```
MIT License
```