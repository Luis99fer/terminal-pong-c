# Project Overview

## Project Name

Terminal Pong in C

---

## Description

This project is a terminal-based implementation of the classic Pong game written in C. It is designed as a turn-based simulation running in a console environment, using standard input/output for interaction and ASCII rendering for visualization.

The objective of the project is to demonstrate fundamental programming concepts in C, including structured programming, state management, control flow, and basic game logic implementation.

---

## Core Functionality

The application simulates a simplified version of Pong with the following behavior:

- Two paddles controlled by separate key inputs
- A ball that moves automatically after each turn
- Collision detection between the ball, paddles, and boundaries
- Score tracking for both players
- A winning condition based on a predefined score threshold

---

## Game Mechanics

The game operates in a turn-based loop:

1. The current game state is rendered in the terminal
2. The user provides an input command
3. The game state is updated based on the input
4. The ball is updated automatically
5. The updated state is rendered again

The loop continues until a player reaches the winning score or the user exits the game.

---

## Controls System

Input is handled through standard input using `getchar()`. Each command is processed sequentially and requires confirmation via Enter.

Supported commands:

- A / Z: Move left paddle up or down
- K / M: Move right paddle up or down
- Space: Skip turn
- Q: Quit the game

---

## Technical Implementation

The project is implemented in C using a modular structure based on functions and data structures.

### Main components:

- GameState: stores the complete state of the game
- Ball: represents the position and direction of the ball
- Paddle: represents player-controlled paddles

### Key concepts used:

- Struct-based state management
- Procedural game loop
- Terminal rendering using ASCII characters
- Input buffering and processing
- Collision detection logic
- Score tracking system

---

## Purpose

The main purpose of this project is educational. It is intended to reinforce core programming concepts in C and demonstrate the ability to build structured applications with clear logic and maintainable code.