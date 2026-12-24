# C Systems & SDL2 Labs

Collection of university C programming coursework covering low-level memory management (Buddy System allocator, custom buffered I/O), bitwise operations, CLI utilities, and modular 2D graphics applications with SDL2.

## Highlights

- **Buddy System Memory Allocator (`task_7`)** — power-of-two block splitting and coalescing driven by command scripts (`malloc`, `free`, `print`).
- **Custom Buffered I/O (`task_6`)** — custom `open` / `read` / `write` / `close` wrappers for buffered file copying.
- **Modular SDL2 Applications (`task_2_2` – `task_2_6`)** — multi-file C architecture separating canvas rendering, input handling, parsing, and core logic.

## Repository Structure

### Systems, Memory & Low-Level C
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `task_7` | Buddy System Allocator | Power-of-two block splitting on allocation and recursive buddy coalescing on free |
| `task_6` | Buffered File I/O | Custom `open`/`read`/`write`/`close` buffered file copy implementation |
| `task_3` | Bitwise Manipulation | Symmetric bit reversal with decimal, binary, and hex output |
| `task_2_5` | Error Handling System | Custom `Assert` WinAPI dialog and `FatalError` exit-code reporting |

### Algorithms, Parsing & CLI
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `task_1` | String Tokenization | Counting and comparing digit vs. operator groups in strings |
| `task_2_1` | File Search by Mask | Directory file search by wildcard masks with deduplication |
| `task_2` | Text Justification | File-based 26-char width text alignment, space distribution, and line wrapping |

### Modular SDL2 Graphics
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `task_2_2` | Sierpiński Curve | Interactive recursive fractal rendering with dynamic iteration control |
| `task_2_3` | Config-Driven Menu | UI menu parsed from text config, keyboard-navigated in SDL2 |
| `task_2_4` | Arkanoid | Paddle/ball/brick collision engine, lives, and level progression |
| `task_2_6` | Raster Paint Editor | Brush, eraser, shapes, color palette, and BMP load/save |
| `task_4` | Chessboard Parity | Interactive square selection and color parity highlighting |
| `task_5` | Fading Trail Motion | Moving point with alpha-blended fading trail |

## Build Example (GCC)

```bash
# Buddy System allocator
gcc -Wall -Wextra -O2 task_7/*.c -o task_7/buddy_alloc

# Custom buffered I/O
gcc -Wall -Wextra -O2 task_6/*.c -o task_6/buffered_io
```
