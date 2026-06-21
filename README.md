# Othello-game

# Reversi (Othello) Game with Graphical User Interface

## Overview

This project is a fully functional implementation of the classic board game **Reversi (Othello)** developed in **C++** using the **Raylib** graphics library. The game features an interactive graphical user interface, real-time move validation, automatic piece flipping, score tracking, and complete implementation of official Reversi rules.

The project was developed to strengthen concepts in **Data Structures and Algorithms**, **Object-Oriented Programming**, and **GUI Development**.

---

## Features

### Interactive Graphical User Interface

* User-friendly game interface built using Raylib
* Graphical representation of the game board
* Mouse-based gameplay interaction
* Real-time board updates

### Game Logic

* Complete implementation of Reversi rules
* Legal move detection
* Automatic piece flipping
* Turn management between players
* Game-over detection

### Score Tracking

* Live score updates
* Piece count for both players
* Winner determination at game completion

### Error Handling

* Invalid move prevention
* Turn validation
* Board boundary checking

---

### Programming Language

* C++

### Graphics Library

* Raylib

### Concepts Applied

* Data Structures
* Algorithms
* Object-Oriented Programming
* Event Handling
* Game Development

---

## Game Rules

Reversi is played on an 8×8 board by two players.

### Objective

Finish the game with more pieces on the board than your opponent.

### How to Play

1. Players take turns placing pieces on the board.
2. A move is valid only if it captures one or more opponent pieces.
3. Captured pieces are automatically flipped to the current player's color.
4. The game ends when neither player can make a legal move.
5. The player with the most pieces wins.


## Algorithms Implemented

### Move Validation

The game checks all eight possible directions from a selected position to determine whether a move is legal according to Reversi rules.

### Piece Flipping

When a valid move is made, all enclosed opponent pieces are identified and flipped automatically.

### Game State Evaluation

The game continuously evaluates:

* Available legal moves
* Current scores
* Game completion conditions

---




