# GAMETRA — Modern Board Games Collection

GAMETRA is a C++17 board-games application developed for the Object-Oriented Programming coursework at the Faculty of Computers and Artificial Intelligence, Cairo University (FCAI-CU). It brings eleven different board games together in one project, with both a console interface and a native Windows GUI.

The project is built around the supplied `BoardGame_Framework.h`, which separates game rules, players, the game engine, and user-interface code.

## 👤 Author

**Malak Khairy**
- **Student ID:** 20251414
- **Section/Lab:** S3 / S4, Lab 3
- **Work arrangement:** Individual project

## 🎓 Academic Context

- **Course:** Object-Oriented Programming
- **Institution:** Faculty of Computers and Artificial Intelligence, Cairo University (FCAI-CU)
- **Framework:** `BoardGame_Framework.h`

## 🌟 Project Overview

GAMETRA includes:

- Eleven playable board games in one application.
- A console application that runs on Windows, Linux, and macOS (subject to compiler compatibility).
- A native Windows GUI with a refreshed purple/lavender interface.
- Human and Random player modes, plus Smart AI for selected games.
- A shared game engine and common board/player abstractions.
- A separate implementation folder for each game.

## 🎮 Games Included

| # | Game | Description |
|---:|---|---|
| 1 | **SUS** | A strategic game where players build SUS combinations and score points. |
| 2 | **Four-in-a-Row** | Connect four pieces in a row, column, or diagonal. |
| 3 | **5x5 Tic-Tac-Toe** | A larger Tic-Tac-Toe board with its own winning rules. |
| 4 | **Word Tic-Tac-Toe** | Form valid words by placing letters on the board. |
| 5 | **Misere Tic-Tac-Toe** | Avoid completing the losing line. |
| 6 | **Diamond Tic-Tac-Toe** | Play Tic-Tac-Toe on a diamond-shaped board. |
| 7 | **4x4 Tic-Tac-Toe** | A piece-moving variation played on a 4x4 board. |
| 8 | **Pyramid Tic-Tac-Toe** | A Tic-Tac-Toe variation using a pyramid-shaped board. |
| 9 | **Numerical Tic-Tac-Toe** | Use numbers instead of X and O to reach the target sum. |
| 10 | **Obstacles Tic-Tac-Toe** | Play around blocked cells on the board. |
| 11 | **Infinity Tic-Tac-Toe** | A Tic-Tac-Toe variation with its own board and move rules. |

The exact rules and valid moves are implemented in each game's source files.

## 🤖 Player Types and Smart AI

Depending on the selected game, players can be:

- **Human** — makes moves manually.
- **Random** — selects a legal move automatically.
- **Smart AI** — uses a game-specific strategy where implemented.

Smart AI is available for **SUS, Four-in-a-Row, Numerical Tic-Tac-Toe, Obstacles Tic-Tac-Toe, and Infinity Tic-Tac-Toe**.

### Smart AI implementation notes

- **SUS:** Uses minimax with alpha-beta pruning and searches the remaining legal moves to maximize the final score difference.
- **Four-in-a-Row:** Uses depth-limited minimax with alpha-beta pruning and a board-position heuristic. The search checks immediate wins and losses and evaluates promising connected pieces and central-column control.

The Four-in-a-Row AI is depth-limited, so it is a heuristic opponent rather than a guarantee of perfect play.

## 🖥️ Application Interfaces

### Windows GUI

The GUI is a native Windows desktop application built with the Win32 API. It provides:

- A game selector.
- Separate player-type selectors.
- A **Start New Game** action.
- A visual board with clickable cells.
- Turn and game-result status.
- Letter/number selection for games that require it.
- Automatic turns for Random and Smart AI players.

For the 4x4 moving variation, select one of your pieces first, then select its destination. For Word and Numerical Tic-Tac-Toe, choose the letter or number before clicking a cell.

### Console Application

The console application displays a numbered game menu. Select a game, configure the players when prompted, and follow the on-screen instructions to make moves.

## 🖼️ Supported Platforms

| Platform | Console | Native GUI |
|---|---:|---:|
| Windows 10/11 | Yes | Yes |
| Linux | Yes | Not included |
| macOS | Yes, subject to compiler compatibility | Not included |

The GUI uses Windows-specific APIs and is only generated when CMake configures the project on Windows.

---

## 🚀 Building and Running GAMETRA

The project uses **CMake 3.20 or newer** and **C++17**. The build places the generated executable(s) in the project root directory, rather than inside `build`.

### 🪟 Windows — MSYS2 UCRT64 (GCC)

#### Prerequisites

Install:
- CMake 3.20+
- MSYS2
- The MSYS2 UCRT64 GCC toolchain
- `mingw32-make`

Open the **MSYS2 UCRT64** terminal and install the required packages:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make
```

#### 1. Open the project directory

Navigate to the folder containing `CMakeLists.txt`. For example:

```bash
cd /c/GAMETRA
```

#### 2. Configure the project

```bash
cmake -S . -B build -G "MinGW Makefiles" \
  -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
```

#### 3. Build both applications

```bash
cmake --build build
```

On Windows, CMake builds:
- `gametra.exe` — console application.
- `gametra_gui.exe` — Windows GUI application.

Both executables are placed in the **project root directory**.

#### 4. Run the GUI

```bash
./gametra_gui.exe
```

#### 5. Run the console application

```bash
./gametra.exe
```

Run the applications with the project root as the working directory so Word Tic-Tac-Toe can locate `dic.txt`.

#### 6. Rebuild after changing the source code

```bash
cmake --build build
```

Close the application before rebuilding if Windows reports that the executable is in use.

### 🪟 Windows — Visual Studio 2022 (MSVC)

#### Prerequisites

- Visual Studio 2022
- **Desktop development with C++** workload
- Windows 10/11 SDK
- CMake 3.20+

Open PowerShell in the project root and configure:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
```

Build the Release configuration:

```powershell
cmake --build build --config Release
```

The generated `gametra.exe` and `gametra_gui.exe` are placed in the project root. Run either application from that directory:

```powershell
.\gametra_gui.exe
```

or:

```powershell
.\gametra.exe
```

### 🐧 Linux — Console Application

The native Windows GUI is not built on Linux. To build the console application, install CMake and a C++17 compiler, then run these commands from the project root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./gametra
```

### 🍎 macOS — Console Application

Install Xcode Command Line Tools and CMake, then run:

```bash
xcode-select --install
brew install cmake
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./gametra
```

The native Windows GUI requires Windows-specific APIs and is not available in this build.

---

## 🕹️ How to Play

### Console

1. Run `gametra`.
2. Select a game by entering its menu number.
3. Enter player names and select player types when prompted.
4. Follow the game's instructions to enter moves.
5. Continue until a player wins or the game ends in a draw.

### Windows GUI

1. Run `gametra_gui.exe` from the project root.
2. Choose a game from the game selector.
3. Choose a player type for each player.
4. Press **Start New Game**.
5. Click the board cells to make moves.
6. Follow the status message and any letter/number selection prompts.

### Word Tic-Tac-Toe dictionary

Word Tic-Tac-Toe uses the `dic.txt` file. Keep it in the project root and launch the application with the project root as its working directory.

## 📁 Project Directory Structure

```text
GAMETRA/
├── gui/
│   └── WinMain.cpp
├── include/
│   ├── BoardGame_Framework.h
│   └── PlayerSetup.h
├── src/
│   ├── main.cpp
│   └── Games/
│       ├── SUS/
│       ├── Four_in_a_row/
│       ├── FiveByFive_Tic_Tac_Toe/
│       ├── Word_Tic_Tac_Toe/
│       ├── Misere_Tic_Tac_Toe/
│       ├── Diamond_Tic_Tac_Toe/
│       ├── FourByFour_Tic_Tac_Toe/
│       ├── Pyramid_Tic_Tac_Toe/
│       ├── Numerical_tic_tac_toe/
│       ├── Obstacles_Tic_Tac_Toe/
│       └── Infinity_Tic_Tac_Toe/
├── CMakeLists.txt
├── dic.txt
├── README.md
└── TEAM.txt
```

### Main Components

- **`include/BoardGame_Framework.h`** — shared board, player, UI, move, and game-engine abstractions.
- **`include/PlayerSetup.h`** — shared console player setup helpers.
- **`src/Games/`** — game-specific board logic and player/UI implementations.
- **`src/main.cpp`** — console application menu and game launchers.
- **`gui/WinMain.cpp`** — native Windows GUI.
- **`dic.txt`** — word list used by Word Tic-Tac-Toe.
- **`CMakeLists.txt`** — CMake build configuration.
- **`TEAM.txt`** — project author and work information.

## 🧰 Build Configuration

The CMake configuration:

- Requires CMake 3.20.
- Uses the C++17 standard.
- Compiles the game implementations into a shared static library.
- Builds the console application on all supported desktop platforms.
- Builds the native GUI target only on Windows.
- Places generated executables in the project root.
- Keeps the `build/` directory for generated CMake build files.
- Installs the applications and `dic.txt` into an optional `bin/` installation directory.

## 🔧 Troubleshooting

- **`cmake` is not recognized:** Install CMake and add it to PATH, then reopen the terminal.
- **No C++ compiler is found:** Install the Visual Studio C++ workload or use the MSYS2 UCRT64 terminal with GCC installed.
- **The GUI executable is missing:** The GUI target is only generated when configuring on Windows.
- **`dic.txt` cannot be opened:** Run the application with the project root as the working directory and make sure `dic.txt` is present there.
- **A source file was added but is not included:** The game source list uses `GLOB CONFIGURE_DEPENDS`; rerun CMake configuration if necessary.
- **The executable cannot be overwritten:** Close the running GAMETRA process and build again.
- **Need a clean build:** Delete the `build/` directory, then rerun the configure and build commands.

## 📚 Project Purpose

GAMETRA was developed to apply Object-Oriented Programming concepts to a collection of playable board games. The shared framework demonstrates abstraction, inheritance, polymorphism, encapsulation, and separation between game logic and user-interface code.


## One-click Windows build and install

On Windows, double-click `BUILD_AND_INSTALL.bat`. It configures the project with CMake,
builds the console and native GUI executables, and installs them into `installed/bin/`.
Required: CMake and a working C++ toolchain (Visual Studio C++ workload or MinGW).

- `installed/bin/gametra.exe` — console version
- `installed/bin/gametra_gui.exe` — Windows GUI version

The GUI target is Windows-only. On Linux/macOS, CMake builds the console version only.
Both interfaces show game instructions before play. The console shows the points summary
after each match; the GUI displays the current match points in its status line. A win awards
3 points and a draw awards 1 point to each player.
