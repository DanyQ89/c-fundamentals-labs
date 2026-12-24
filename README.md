# C Systems & SDL2 Labs

Collection of university C programming coursework covering low-level memory management (Buddy System allocator, custom buffered I/O), bitwise operations, CLI utilities, and modular 2D graphics applications with SDL2.

## Highlights

- **Buddy System Memory Allocator (`07-buddy-allocator`)** — power-of-two block splitting and recursive coalescing driven by command scripts (`malloc`, `free`, `print`).
- **Custom Buffered I/O (`06-buffered-io`)** — custom `open` / `read` / `write` / `close` wrappers for buffered file copying.
- **Modular SDL2 Applications (`09-sierpinski-curve` – `13-raster-paint`)** — multi-file C architecture separating canvas rendering, input handling, parsing, and core logic.

## Repository Structure

### Systems, Memory & Low-Level C
| Directory | Task | Platform | Summary |
| :--- | :--- | :---: | :--- |
| `07-buddy-allocator` | Buddy System Allocator | Cross-platform | Power-of-two block splitting on allocation and recursive buddy coalescing on free |
| `06-buffered-io` | Buffered File I/O | Cross-platform | Custom `open`/`read`/`write`/`close` buffered file copy implementation |
| `03-bit-reversal` | Bitwise Manipulation | Cross-platform | Symmetric bit reversal with decimal, binary, and hex output |
| `12-error-handling` | Error Handling System | Windows (WinAPI) | Custom `Assert` WinAPI dialog and `FatalError` exit-code reporting |

### Algorithms, Parsing & CLI
| Directory | Task | Platform | Summary |
| :--- | :--- | :---: | :--- |
| `01-string-groups` | String Tokenization | Cross-platform | Counting and comparing digit vs. operator groups in strings |
| `02-text-justification` | Text Justification | Cross-platform | File-based 26-char width text alignment, space distribution, and line wrapping |
| `08-file-search-mask` | File Search by Mask | Windows (WinAPI) | Directory file search by wildcard masks with deduplication (`test.py` test script) |

### Modular SDL2 Graphics
| Directory | Task | Platform | Summary |
| :--- | :--- | :---: | :--- |
| `04-chessboard-parity` | Chessboard Parity | SDL2 | Interactive square selection and color parity highlighting |
| `05-fading-trail` | Fading Trail Motion | SDL2 | Moving point with alpha-blended fading trail |
| `09-sierpinski-curve` | Sierpiński Curve | SDL2 | Interactive recursive fractal rendering with dynamic iteration control |
| `10-sdl2-menu` | Config-Driven Menu | SDL2 / Win32 | UI menu parsed from text config, keyboard-navigated in SDL2 |
| `11-arkanoid` | Arkanoid | SDL2 / Win32 | Paddle/ball/brick collision engine, lives, and level progression |
| `13-raster-paint` | Raster Paint Editor | SDL2 + WinAPI | Brush, eraser, shapes, color palette, and BMP load/save via Windows file dialogs |

## Build & Dependencies

### Core Systems & CLI Labs (GCC / Clang)
```bash
# Buddy System allocator
gcc -Wall -Wextra -O2 07-buddy-allocator/*.c -o buddy_alloc

# Custom buffered I/O
gcc -Wall -Wextra -O2 06-buffered-io/*.c -o buffered_io

# Text justification / Bit reversal
gcc -Wall -Wextra -O2 02-text-justification/main.c -o text_justify
gcc -Wall -Wextra -O2 03-bit-reversal/main.c -o bit_reversal
```

### SDL2 Labs
Install SDL2 development headers first:
- **Ubuntu / Debian:** `sudo apt install libsdl2-dev libsdl2-ttf-dev`
- **macOS (Homebrew):** `brew install sdl2 sdl2_ttf`
- **Windows (MSYS2 / MinGW):** `pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf`

Example build with `pkg-config`:
```bash
# Single-file SDL2 lab
gcc -Wall -Wextra -O2 04-chessboard-parity/main.c $(pkg-config --cflags --libs sdl2) -lm -o chessboard

# Multi-file SDL2 lab
gcc -Wall -Wextra -O2 09-sierpinski-curve/*.c $(pkg-config --cflags --libs sdl2) -lm -o sierpinski
```
