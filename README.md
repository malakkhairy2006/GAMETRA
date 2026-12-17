# GAMETRA
A universe of board games, built on the course `BoardGame_Framework.h` (unchanged).

## Games
SUS, Four-in-a-Row, 5x5, Word, Misere, Diamond, 4x4, Pyramid, Numerical, Obstacles, Infinity.
Every game supports Human and Random players. Numerical, Obstacles and Infinity also have a Smart AI.

## Build (CMake 3.13+, C++17)
```bash
cmake -S . -B build
cmake --build build --config Release
```
With Visual Studio the programs are in `build/Release/`; with MinGW or Linux, in `build/`.
- `gametra`: console version
- `gametra_gui`: Windows GUI (built on Windows only)

Keep `dic.txt` in the folder you run from (CMake copies it next to the build).

## How to play
Console: pick a game, then enter names, player types and coordinates (counted from 0).
GUI: pick a game and player types, press **New Game**, then click cells.
- Word and Numerical: choose the letter or number in the list, then click a cell.
- 4x4: click your token, then an adjacent empty cell.
- Four-in-a-Row: click anywhere in a column.

## Layout
- `include/` framework and shared player setup
- `src/main.cpp` console menu
- `src/Games/` one folder per game
- `gui/WinMain.cpp` Windows GUI

## Design
Each game extends `bgf::Board<T>` for its rules and `bgf::ConsoleUI<T>` for input. `bgf::GameEngine<T>` runs both
the console loop (`run`) and the GUI (`submit_move`, `step_ai`), so game rules are shared.
