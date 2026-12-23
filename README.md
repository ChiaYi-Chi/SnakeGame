# Snake Game — C++/CLI Windows Forms

Final project of *Computer Programming and Application* (程式語言及其應用), National Central University, Fall 2026.
Author: Chia-Yi Chi (季佳儀), Department of Mathematics.

An object-oriented Snake game for Visual Studio (C++/CLI Windows Forms) with:

- three game modes: **Classic** (wrap around the border), **Time Attack** (90 seconds) and **Level Mode** (3 lives, 3 map stages + a boss stage)
- three difficulties: Easy, Normal, Hard
- four special items: Golden Apple, Speed Down, Shrink, Poison
- a boss stage against an AI snake that finds the food with breadth-first search (BFS)
- a top-10 leaderboard for every mode, saved to text files

Demo video: <https://youtu.be/OjYxK0DubVs>

## Build and run

1. Open `SnakeGame.slnx` in Visual Studio (2022 version 17.13 or later, or a newer Visual Studio).
2. Choose `Debug` / `x64` and press **F5**.

Requirements: the "Desktop development with C++" workload with **C++/CLI support**, and the .NET Framework 4.7.2 targeting pack.

## Controls

| Key | Action |
|---|---|
| Arrow keys / W A S D | move; in the menu: Up/Down = mode, Left/Right = difficulty |
| Space / Enter | start, pause, next stage, play again |
| P | pause |
| R | restart |
| M / Esc | back to the menu |
| H | (in the menu) leaderboards |

Backdoor keys for the demo: **G** grow by 5, **I** invincible on/off, **L** clear the stage / level up,
**B** spawn the next item, **T** Time Attack: 5 seconds left, **K** knock out the boss for 3 seconds.

## Files

| Path | Content |
|---|---|
| `SnakeGame/data_format.h` | shared structures, enums and constants (`namespace SnakeGame`) |
| `SnakeGame/game_object.h/.cpp` | base class `GameObject`, `Food`, `Obstacle` |
| `SnakeGame/snake.h/.cpp` | `Snake` (body array, move, grow, shrink) |
| `SnakeGame/ai_snake.h/.cpp` | `AISnake`: the boss, BFS path finding |
| `SnakeGame/item.h/.cpp` | abstract class `Item` and the four special items |
| `SnakeGame/stage.h/.cpp` | the four maps and `StageLibrary` |
| `SnakeGame/leaderboard.h/.cpp` | `Leaderboard`: top 10, bubble sort, file I/O |
| `SnakeGame/game_manager.h/.cpp` | `GameManager`: all game rules and the state machine |
| `SnakeGame/Form1.h` | window, timer (game loop), keyboard, drawing |
| `SnakeGame/tests/` | unit tests and experiments (g++, see its README) |
| `docs/` | Doxygen documentation (published with GitHub Pages) |
| `Doxyfile` | run `doxygen Doxyfile` in this folder to rebuild `docs/` |
