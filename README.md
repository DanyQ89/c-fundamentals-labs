# C Systems & SDL2 Labs

Collection of university C programming coursework covering low-level memory management (Buddy System allocator, custom buffered I/O), bitwise operations, CLI utilities, and modular 2D graphics applications with SDL2.

## Highlights

- **Buddy System Memory Allocator (`07-buddy-allocator`)** — power-of-two block splitting and recursive coalescing driven by command scripts (`malloc`, `free`, `print`).
- **Custom Buffered I/O (`06-buffered-io`)** — custom `open` / `read` / `write` / `close` wrappers for buffered file copying.
- **Modular SDL2 Applications (`09-sierpinski-curve` – `13-raster-paint`)** — multi-file C architecture separating canvas rendering, input handling, parsing, and core logic.

## Repository Structure

### Systems, Memory & Low-Level C
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `07-buddy-allocator` | Buddy System Allocator | Power-of-two block splitting on allocation and recursive buddy coalescing on free |
| `06-buffered-io` | Buffered File I/O | Custom `open`/`read`/`write`/`close` buffered file copy implementation |
| `03-bit-reversal` | Bitwise Manipulation | Symmetric bit reversal with decimal, binary, and hex output |
| `12-error-handling` | Error Handling System | Custom `Assert` WinAPI dialog and `FatalError` exit-code reporting |

### Algorithms, Parsing & CLI
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `01-string-groups` | String Tokenization | Counting and comparing digit vs. operator groups in strings |
| `02-text-justification` | Text Justification | File-based 26-char width text alignment, space distribution, and line wrapping |
| `08-file-search-mask` | File Search by Mask | Directory file search by wildcard masks with deduplication |

### Modular SDL2 Graphics
| Directory | Task | Summary |
| :--- | :--- | :--- |
| `04-chessboard-parity` | Chessboard Parity | Interactive square selection and color parity highlighting |
| `05-fading-trail` | Fading Trail Motion | Moving point with alpha-blended fading trail |
| `09-sierpinski-curve` | Sierpiński Curve | Interactive recursive fractal rendering with dynamic iteration control |
| `10-sdl2-menu` | Config-Driven Menu | UI menu parsed from text config, keyboard-navigated in SDL2 |
| `11-arkanoid` | Arkanoid | Paddle/ball/brick collision engine, lives, and level progression |
| `13-raster-paint` | Raster Paint Editor | Brush, eraser, shapes, color palette, and BMP load/save |

## Build Example (GCC)

```bash
# Buddy System allocator
gcc -Wall -Wextra -O2 07-buddy-allocator/*.c -o buddy_alloc

# Custom buffered I/O
gcc -Wall -Wextra -O2 06-buffered-io/*.c -o buffered_io
```
