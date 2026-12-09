# Snake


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
