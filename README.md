# GAMETRA: Modern Board Games Collection

GAMETRA is a C++17 collection of eleven board games, built for the Object-Oriented Programming course at the Faculty of Computers and Artificial Intelligence, Cairo University (FCAI-CU). It has a console version and a native Windows GUI, both built on `BoardGame_Framework.h`, which separates game rules, players, the game engine and user-interface code.

## 👤 Author

**Malak Khairy**
- **Student ID:** 20251414
- **Section/Lab:** S3 / S4, Lab 3
- **Work arrangement:** Individual project

## 🎮 Games

| # | Game | How you win |
|---:|---|---|
| 1 | **SUS** | Player 1 places S, Player 2 places U. Completing an S-U-S line scores a point. Most points on a full 3×3 board wins. |
| 2 | **Four-in-a-Row** | Connect four across, down or diagonally on a 6×7 board. |
| 3 | **5×5 Tic-Tac-Toe** | Play 24 moves. Most three-in-a-row lines wins. |
| 4 | **Word Tic-Tac-Toe** | Place letters and complete a valid three-letter word. |
| 5 | **Misère Tic-Tac-Toe** | Avoid making three in a row. Whoever makes it loses. |
| 6 | **Diamond Tic-Tac-Toe** | Make a line of 3 and a line of 4 in different directions, sharing at most one cell. |
| 7 | **4×4 Tic-Tac-Toe** | Slide your tokens to an adjacent empty cell and line up three. |
| 8 | **Pyramid Tic-Tac-Toe** | Get three in a line on a board with rows of 1, 3 and 5 cells. |
| 9 | **Numerical Tic-Tac-Toe** | Player 1 uses odd numbers, Player 2 even. Complete a line totalling 15. |
| 10 | **Obstacles Tic-Tac-Toe** | Connect four on a 6×6 board. Two cells become blocked after each round. |
| 11 | **Infinity Tic-Tac-Toe** | Only six marks stay on the board and the oldest disappears. Make three in a row. |

## ✨ GUI Features

- Pink and purple theme with the GAMETRA logo and icon.
- Main menu with all eleven games.
- "How to play" instructions before and during each game.
- Custom player names (up to 14 characters).
- Fullscreen button (or **F11**).
- **Restart**, **Exit game** (back to the main menu) and **Quit** buttons.
- Win, lose and draw banner with sound effects.
- Match points: 3 for a win, 1 each for a draw.

**Esc** leaves fullscreen, or returns to the main menu when not in fullscreen.

## 🤖 Player Types

- **Human:** clicks to make moves.
- **Random:** picks a legal move automatically.
- **Smart AI:** available in **Misère** (minimax search) and **Word Tic-Tac-Toe** (looks for a word-completing move, otherwise uses a heuristic).

## 🚀 Build and Run (Windows, MSYS2 UCRT64)

Requires CMake 3.20 or newer. In the **MSYS2 UCRT64** terminal, install the tools:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make
```

Then, from the folder that contains `CMakeLists.txt`:

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
./gametra_gui.exe    # GUI version
./gametra.exe        # console version
```

Both programs are created in the project root. Run them from there so they can find `dic.txt` (copied from `src/Games/` during setup) and, for the GUI, the `assets` folder.

## 📁 Project Structure

```text
GAMETRA/
├── assets/            logo, icons and sounds
├── gui/
│   ├── WinMain.cpp    Windows GUI
│   └── app.rc         application icon
├── include/
│   └── BoardGame_Framework.h
├── src/
│   └── Games/
│       ├── one folder for each of the 11 games
│       ├── main.cpp   console menu
│       └── dic.txt    word list
├── CMakeLists.txt
├── README.md
└── TEAM.txt
```

## 🔧 Troubleshooting

- **`cmake` is not recognized:** use the MSYS2 UCRT64 terminal, or add CMake to your PATH.
- **The program cannot be overwritten:** close the running game and build again.
- **Logo or sounds are missing:** check that the folder is named `assets` and sits in the project root.
- **Generator or cache errors:** delete the `build` folder and run both build commands again.

---

Made with ♥ by Malak Khairy
