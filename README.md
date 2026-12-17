# GAMETRA
A board-game collection built on the course `BoardGame_Framework.h`.

## Games
SUS, Four-in-a-Row, 5x5, Word, Misere, Diamond, 4x4, Pyramid, Numerical, Obstacles, and Infinity.
The console version supports Human and Random players. Smart AI is implemented for Numerical, Obstacles, and Infinity.
The Windows GUI provides the same games and player choices supported by each game.

## Requirements
- CMake 3.13 or newer
- A C++17 compiler
- Windows SDK for the Windows GUI target

## Build
From the `GAMETRA` project folder:

### Windows (Visual Studio)
```powershell
cmake -S . -B build
cmake --build build --config Release
```

### MinGW / Linux
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Install the executable
CMake does not install the executable merely because the game is launched. Run the install step once after building:

### Windows (PowerShell)
```powershell
cmake --install build --config Release --prefix "$PWD\installed"
```

The installed files are placed in `installed/bin/`:
- `gametra.exe` — console game
- `gametra_gui.exe` — Windows GUI (Windows builds only)
- `dic.txt` — dictionary required by Word Tic-Tac-Toe

Run `installed/bin/gametra.exe` or `installed/bin/gametra_gui.exe`.

### MinGW / Linux
```bash
cmake --install build --prefix "$PWD/installed"
```

The console executable and `dic.txt` are installed under `installed/bin/`.

## How to play
Console: choose a game, then enter player names, player types, and coordinates (0-based).
GUI: choose a game and player types, press **New Game**, then click cells.
- Word and Numerical: choose a letter or number, then click a cell.
- 4x4: select your token, then select an adjacent empty cell.
- Four-in-a-Row: click a column.

Run the game with `installed/bin` as its working directory so Word Tic-Tac-Toe can find `dic.txt`.

## Layout
- `include/` — supplied framework and shared player setup
- `src/main.cpp` — console menu
- `src/Games/` — game implementations
- `gui/WinMain.cpp` — Windows GUI entry point

## Design
Each game extends the framework's board abstraction for its rules and uses the shared game engine. The console and GUI provide separate ways to interact with the same game logic.

## Submission note
The assignment instructions prohibit submitting executable or object files. Build/install locally when testing; keep generated binaries out of the submission ZIP.
