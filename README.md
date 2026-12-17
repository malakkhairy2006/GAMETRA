# GAMETRA — Board Games Collection

GAMETRA is a C++17 board-games application built on the supplied `BoardGame_Framework.h` framework.

## 1. Games included

The application menu contains:

1. SUS
2. Four-in-a-Row
3. 5x5 Tic-Tac-Toe
4. Word Tic-Tac-Toe
5. Misere Tic-Tac-Toe
6. Diamond Tic-Tac-Toe
7. 4x4 Tic-Tac-Toe
8. Pyramid Tic-Tac-Toe
9. Numerical Tic-Tac-Toe
10. Obstacles Tic-Tac-Toe
11. Infinity Tic-Tac-Toe

The console and Windows GUI use the shared game framework. Available player types depend on the selected game's implementation. Smart AI is implemented for SUS, Four-in-a-Row, Numerical, Obstacles, and Infinity Tic-Tac-Toe. The SUS AI uses a complete minimax search with alpha-beta pruning; the Four-in-a-Row AI uses depth-limited minimax with alpha-beta pruning and a board-position heuristic.

## Smart AI notes (Task 6)

- **SUS:** The Smart AI searches the remaining legal moves until the board is full. It uses minimax to maximize its final score difference (`its score - opponent score`) and alpha-beta pruning to avoid exploring branches that cannot affect the decision.
- **Four-in-a-Row:** The Smart AI uses depth-limited minimax (five plies after each candidate move) with alpha-beta pruning. Its evaluation function rewards central-column control and promising groups of two or three connected pieces, while penalizing opponent threats. Immediate wins and losses are checked before the heuristic evaluation.
- In both games, the Smart AI is selected as player type **3. Smart AI** in the console, or **Smart AI** in the Windows GUI player-type list.

The Four-in-a-Row search is intentionally depth-limited, so it is a strong heuristic opponent rather than a proof of perfect play. Make sure you understand the search, evaluation, and pruning logic before demonstrating it.

## 2. Requirements

### Windows

Choose one of these C++ development environments:

- **Recommended:** Windows 10/11, CMake 3.15 or newer, and Visual Studio 2022 with the **Desktop development with C++** workload (MSVC compiler and Windows SDK).
- Alternatively: MSYS2 with the **UCRT64** environment, GCC, and CMake installed.

No Qt or other third-party GUI framework is required. The GUI target is a native Windows application and is only generated on Windows.

### Linux

CMake 3.15 or newer and a C++17 compiler such as GCC or Clang are required. The console application can be built on Linux; the native Windows GUI target is not built there.

## 3. Windows installation — Visual Studio 2022 (step by step)

### Step 1 — Install the tools

1. Install **Visual Studio 2022 Community**.
2. In Visual Studio Installer, select **Desktop development with C++**.
3. Make sure the MSVC C++ build tools, Windows 10/11 SDK, and C++ CMake tools are selected.
4. Install CMake 3.15 or newer if it was not installed with Visual Studio.
5. Restart the terminal after installation so Windows can find `cmake`.

### Step 2 — Extract the project

1. Extract the submitted ZIP file to a normal writable folder, for example `C:\GAMETRA`.
2. Open the extracted `GAMETRA` project folder. It should contain `CMakeLists.txt`, `dic.txt`, `include`, `src`, and `gui`.

### Step 3 — Open a terminal in the project folder

In File Explorer, open the `GAMETRA` folder, click the address bar, type `powershell`, and press Enter.

### Step 4 — Configure the project

Run:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
```

This creates the Visual Studio build files inside the `build` folder. If CMake reports that the Visual Studio generator is unavailable, install the Visual Studio C++ workload and try again.

### Step 5 — Compile the application

Run:

```powershell
cmake --build build --config Release
```

Wait for the build to finish. The console and Windows GUI executables should be generated in the build output folders.

### Step 6 — Install the application files

Run this once:

```powershell
cmake --install build --config Release --prefix "$PWD\installed"
```

CMake copies the executable(s) and the required `dic.txt` file into the `installed\bin` folder.

### Step 7 — Run the console game

Run:

```powershell
Set-Location .\installed\bin
.\gametra.exe
```

The GAMETRA menu will appear. Enter the number of the game you want to play. Follow the prompts to select player types and make moves.

### Step 8 — Run the Windows GUI

From the same `installed\bin` folder, run:

```powershell
.\gametra_gui.exe
```

Choose a game and player types, press **New Game**, and interact with the board. Some games require selecting a token/letter/number before selecting a cell; Four-in-a-Row uses column selection.

**Important:** Run the application with `installed\bin` as the current working directory so Word Tic-Tac-Toe can locate `dic.txt`. If you open the executable by double-clicking it and Word Tic-Tac-Toe cannot find its dictionary, launch it using the PowerShell commands above.

## 4. Windows installation — MSYS2 UCRT64 (alternative)

1. Install MSYS2.
2. Open the **MSYS2 UCRT64** terminal.
3. Install the compiler and CMake if they are not already installed:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

4. Navigate to the extracted project folder. Example:

```bash
cd /c/GAMETRA
```

5. Configure and build:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

6. Install:

```bash
cmake --install build --prefix "$PWD/installed"
```

7. Run from the installation folder:

```bash
cd installed/bin
./gametra.exe
```

If the GUI target was built successfully, run `./gametra_gui.exe` from the same folder.

## 5. Linux — console build

From the project folder, run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build --prefix "$PWD/installed"
cd installed/bin
./gametra
```

The native Windows GUI is not available in this Linux build.

## 6. How to play

- **Console:** select a game from the menu, enter player names/types when prompted, and follow the move instructions. Coordinates are 0-based where the game requests row and column values.
- **GUI:** select a game and player types, press **New Game**, and click the board. Follow any token/letter/number selection prompts shown by the interface.
- **Word Tic-Tac-Toe:** the game reads its word list from `dic.txt`. Keep this file in the same `installed/bin` folder as the executable and launch the game with that folder as the working directory.

## 7. Project structure

- `include/` — supplied framework and shared player setup.
- `src/main.cpp` — console application menu.
- `src/Games/` — individual game board, move, player, and UI implementations.
- `gui/WinMain.cpp` — native Windows GUI entry point.
- `dic.txt` — dictionary used by Word Tic-Tac-Toe.
- `CMakeLists.txt` — build and installation configuration.
- `TEAM.txt` — project author and work information.

## 8. Build troubleshooting

- **`cmake` is not recognized:** install CMake, restart the terminal, and verify that CMake is added to PATH.
- **No C++ compiler is found:** install the Visual Studio 2022 Desktop development with C++ workload, or use the MSYS2 UCRT64 terminal with its GCC package installed.
- **The GUI target is missing:** the GUI target is generated only when configuring on Windows.
- **Word Tic-Tac-Toe reports that `dic.txt` cannot be opened:** confirm that `dic.txt` exists in `installed/bin` and launch the executable with `installed/bin` as the current working directory.
- **Need a clean rebuild:** delete the `build` folder, then repeat the configure and build commands.

## 9. Development notes

- The project is maintained as an individual C++ learning project.
- Build outputs belong in the local `build` and `installed` directories; they are generated automatically and are not part of the source code.
- The supplied `include/BoardGame_Framework.h` is used as the common framework. Game-specific behavior is implemented in derived classes under `src/Games/`.
