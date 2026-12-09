# Snake 🐍


## Dependencies

Raylib (handled by CMake, compiled from source)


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
