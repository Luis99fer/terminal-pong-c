# Controls Guide

This document explains the keyboard controls used in the Terminal Pong game.

The game is turn-based, meaning each player inputs a command and then the game updates the state.

---

## Player Controls

| Key | Action |
|-----|--------|
| `A` | Move left paddle up |
| `Z` | Move left paddle down |
| `K` | Move right paddle up |
| `M` | Move right paddle down |
| `Space` | Skip turn (no movement) |
| `Q` | Quit the game |

---

## Game Behavior

After each input:

- The ball moves automatically
- Collision with paddles is checked
- Score is updated if the ball passes a boundary
- The screen is re-rendered

---

## Winning Condition

A player wins when they reach:

```text id="w8k2lm"
21 points
```