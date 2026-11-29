# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

## How to play
Commands: move F R (e.g. move 2 3), inspect, collect X, use X, unlock CODE, board, map, goals, save, load, help, quit.
Floor and room numbers typed by the player start at 1. Inside the code they are 0-based indexes.

## Run the project
1. g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
2. ./last_train   (run from the project folder, because paths are relative)
3. Choose a starting room, then type commands.

## Verify determinism
./last_train < data/sample_commands.txt > out/run1.txt
./last_train < data/sample_commands.txt > out/run2.txt
diff out/run1.txt out/run2.txt
No output from diff means both runs are identical.
Expected end of the sample run: Energy 81, Time 37, Score 60.

## Design decisions
- Time maximum is 100 (the PDF says Energy and Time are clamped between 0 and 100). The starting Time is 50.
- Lift 1 links rooms R2 or R3 on F1 with R2 or R3 on F2.
- Energy Packs, the Emergency Toolkit and the Observation Token are used on pickup and never enter the inventory.
- The Fuse is consumed when installed. The Medical Kit and Cat Carrier stay in the inventory.
- A rejected action costs no Energy or Time.
- Ending the game with quit is recorded as DEFEAT in game_summary.txt.
- Clue digits are hidden until the player uses inspect.

## Sample run
data/sample_commands.txt is a partial run (Master Key, clue 4, Fuse installed, Lift Pass). Its output is in out/.
