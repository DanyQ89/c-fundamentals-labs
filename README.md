# C Fundamentals & SDL2 Labs

Collection of university C programming coursework focused on modular C architecture, manual memory management, parsing, and 2D graphics with SDL2.

## Repository Structure

| Module | Focus Area |
| :--- | :--- |
| `task_1`, `task_1_2`, `task_2` | Core C syntax, control flow, arrays, and unit testing |
| `task_2_2` – `task_2_6` | Multi-file C applications with **SDL2**: custom canvas rendering, input handling, file parsing, and error handling |
| `task_3`, `task_5` | Algorithms and low-level C exercises |
| `task_6`, `task_7` | Custom buffer implementation and modular header/source separation |

## Tech Stack
- **Language:** C (C99/C11)
- **Graphics:** SDL2
- **Build:** GCC / Clang / MSVC

## Build Example (GCC)
```bash
# Single-file task
gcc -Wall -Wextra -O2 task_1/main.c -o task_1/app

# Multi-file task
gcc -Wall -Wextra -O2 task_6/*.c -o task_6/app
```
