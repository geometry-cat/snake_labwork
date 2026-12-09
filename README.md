# Snake 🐍


## Dependencies

- **Linux**: gcc, cmake
- **Windows**: MSVC (Visual Studio), cmake

## How to build


### 1. Clone this repo:
(or just download it)

```Shell
git clone https://github.com/geometry-cat/snake_labwork.git
```


### 2. Use cmake:

Install CMake if you don't have it and run the following commands in the folder you get after cloning this repo

```Shell
cmake -S . -B build
cmake -build build
```

The project will be built in the `build` folder.

On Windows, the exe is located at `build\Debug\snake_labwork.exe` when built with MSVC.

Tested to work on Windows and Linux (Arch Linux).


## Controls

| Keys | Action |
| :---: | :--- |
| `w / up arrow` | Moves the snake up on the next turn |
| `s / down arrow` | Moves the snake down on the next turn |
| `a / left arrow` | Moves the snake left on the next turn |
| `d / right arrow` | Moves the snake right on the next turn |
| `p` | Opens up the pause menu |
| `F5` | Opens up the debug menu |
| `Escape` | Quits the game |


## Testing

The debug build on linux enables address sanitizer to look for memory leaks

All build types on all tested compilers have maximum warning settings and treat warnings as errors.


## Test checklist

- [x] Try opposite direction keys and rapid turns between two ticks.
- [x] Grow the snake past its initial capacity to trigger realloc; verify no segment is lost or corrupted.
- [x] Run the game under a memory checker through several restarts and confirm there are no leaks or invalid accesses.
- [x] Eat several foods and verify that the body stays ordered and grows once per food.
- [x] Hit every wall and deliberately collide with the body.
- [x] Test entering a tail cell that is being vacated.
- [x] Use a nearly full board to verify food placement and the full-board win condition.
- [x] Pause, resume, lose, and restart; confirm that the score, length, and speed reset.
- [x] Start with no high-score file, save a new record, restart the program, and test malformed file contents.

### Contribution Table

| Team Member | Contributions |
|---|---|
| **Artiom Poleacov (geometry-cat)** | Project initialization and structure; grid implementation; game state and player data structures; input handling and modularization; GUI and button system; pause menu; grid resizing and rendering; score display; restart functionality; start, win and game-over screens; difficulty progression; persistent high-score system; save-file error handling. |
| **Oleg Ratsa (Tealgaro)** | Snake movement and rendering; snake body implementation and growth; food generation and eating mechanics; movement input buffering; pause and debug functionality; collision handling; memory management and allocation error handling; resource cleanup; AddressSanitizer integration; MSVC build fixes; README documentation and testing checklist. |

