# GAMETRA
A Universe of Board Games.

## Project status
This repository contains the console implementation currently included in the submitted archive:
- Numerical Tic-Tac-Toe
- Obstacles Tic-Tac-Toe
- Infinity Tic-Tac-Toe

The supplied `BoardGame_Framework.h` is used as the common game framework. Keep this file unchanged, as required by the assignment's Open/Closed Principle constraint.

## Requirements
- CMake 3.10 or newer
- A C++17-compatible compiler

## Build

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

Run the executable:

- Windows: `build\Debug\GAMETRA.exe` or `build\GAMETRA.exe` depending on the generator/configuration.
- Linux/macOS: `./build/GAMETRA`

For a Visual Studio CMake workflow, open the folder containing `CMakeLists.txt` and select the `GAMETRA` startup target.

## Source layout

```text
GAMETRA-main/
├── include/
│   └── BoardGame_Framework.h
├── src/
│   ├── main.cpp
│   └── Games/
│       ├── Numerical_tic_tac_toe/
│       ├── Obstacles_Tic_Tac_Toe/
│       └── Infinity_Tic_Tac_Toe/
├── CMakeLists.txt
└── README.md
```

## Framework overview
Each game supplies game-specific board and console UI classes. The shared `bgf::GameEngine<T>` controls the game loop and delegates move handling, win/loss/draw checks, and display operations to the framework abstractions. See `docs/Task1_Framework_Design.md` for the framework and XO extension design overview.

## Important submission note
This archive is a code snapshot, not the complete assignment submission. Check the assignment checklist separately for the required team games, individual games, report, screenshots, video, and peer review. The implementation and testing of group games and menu integration must remain the team's own work under the assignment's academic-integrity rules.
