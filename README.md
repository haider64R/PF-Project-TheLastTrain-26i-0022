# The Last Train

A C++17 terminal game for CS-1002 Programming Fundamentals (AI & DS). Explore a five-floor building, rescue the passenger and cat, solve the cabinet puzzle, and prepare the last train before time or energy reaches zero.

## Build and play

Run these commands from the project root.

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
mkdir -p out
./last_train
```

Enter a starting floor and room, such as `4 2`. Pick an action from the numbered menu and enter `1` when prompted to continue. Option 9 loads a save, and option 10 lists item symbols and action costs.

## Project files

| Folder | Contents |
| --- | --- |
| `include/` | Module interfaces, constants, item symbols, and objective indices |
| `src/core/` | Terminal display, simulation, map parsing, game rules, and file handling |
| `data/` | Building map, initial state, and five replayable test inputs |
| `out/` | Runtime save and summary files, plus the completed [sample run](out/sample-run/) |
| `docs/` | [Architecture](docs/Project_Diagram.jpg), [game flow](docs/Flowchart.png), and [console capture](docs/ConsoleUI.png) |

The game stores player state in primitive variables and fixed-size parallel arrays. The simulation calls the movement and puzzle modules to apply game rules, the viewer to redraw the terminal, and the logger to save or restore state.

## Reproduce the winning run

Run the same input twice and compare the console output and reports.

```bash
./last_train < data/test-win.txt > out/run-1-console.txt
cp out/game_summary.txt out/run-1-summary.txt
./last_train < data/test-win.txt > out/run-2-console.txt
diff -u out/run-1-console.txt out/run-2-console.txt
diff -u out/run-1-summary.txt out/game_summary.txt
diff -u out/sample-run/game_summary.txt out/game_summary.txt
```

The comparisons should print nothing. The report should show victory with **520 points, 21 energy, and 1 time**. Each run replaces the runtime `out/game_summary.txt`.

The sample save was made at F5-R2 just before using the Train Key. To resume it in a fresh copy of the project, copy `out/sample-run/savegame.txt` to `out/savegame.txt`. Start the game, select a valid room, choose **9** to load, then choose **4** and enter `^` to finish the mission. The report's action counters only cover the current program run.

See [TESTS.md](data/TESTS.md) for the other sample inputs and expected results.
