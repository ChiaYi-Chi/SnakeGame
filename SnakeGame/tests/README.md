# Tests and experiments (not part of the Visual Studio project)

The game logic (everything except `Form1.h`) is plain C++, so it can be built and
tested without Windows Forms. These programs build it with g++ and play the game
automatically (a BFS "autopilot" player).

Build and run one test (from this folder, Linux / macOS / MSYS2):

    SRC="../game_object.cpp ../snake.cpp ../game_manager.cpp ../stage.cpp ../item.cpp ../ai_snake.cpp ../leaderboard.cpp"
    g++ -std=c++14 -O2 -I. -I.. test_boss.cpp $SRC -o test_boss && ./test_boss

| File | What it checks |
|---|---|
| `test_modes.cpp` | menu, Classic / Time Attack / Level rules, speed levels, clock |
| `test_items.cpp` | the four items, item life time, spawn probabilities |
| `test_boss.cpp` | AI boss: stun / respawn, race rules, win rates |
| `test_leaderboard.cpp` | bubble sort, insert, file save / load, name entry |
| `experiments.cpp` | numbers used in the report (Section V) |
| `exp_think.cpp` | run time of `AISnake::think()` |

The tests write leaderboard files (`snake_rank_*.txt`) in the current folder.
