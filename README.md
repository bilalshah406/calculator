# Raylib C++ GUI Calculator

A simple desktop calculator built with **C++** and **Raylib** on Linux.

![Calculator Screenshot](calculator.png)

## Features

- Basic arithmetic: addition (`+`), subtraction (`-`), multiplication (`*`), and division (`/`)
- Clear (`C`) button to reset the calculator
- Hover highlight when moving the mouse over buttons
- Division-by-zero protection (displays `Error`)

## Concepts Used

- **Data Types:** `int`, `double`, `char`, `bool`
- **Control Structures:** `if`, `else if`, `else`, `switch` / `case`
- **Loops:** `while` game/window loop and nested `for` loops for the 4×4 button grid
- **Arrays:** 2D `char` array for button labels and `char` arrays for display text
- **Functions & Pointers:** helper functions with pass-by-pointer (`bool *ok`)

## Build & Run (Linux)

### Requirements
- `g++`
- `raylib`

### Commands
```bash
g++ main.cpp -lraylib -o calculator
./calculator
``` 
