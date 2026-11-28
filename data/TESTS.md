Run from the game folder. For example:

```bash
mkdir -p out
./last_train < data/test-invalid.txt
cat out/game_summary.txt
```

Each input file contains the keys you would type to play one test. The extra `1` after a turn answers the continue prompt.

| Input file | Expected result |
| --- | --- |
| `test-win.txt` | Victory with 520 points, 21 energy, and 1 time. |
| `test-time-depleted.txt` | 50 inspections at F1-R1 end in defeat with 50 energy, 0 time, and 0 points. |
| `test-invalid.txt` | Crossing the wall from F4-R2 to F4-R3 and typing `abc` at the menu are both rejected. The player stays in F4-R2 with 100 energy and 50 time. |
| `test-energy-packs.txt` | The F1-R4 map shows two packs, then one, then zero. A third pickup is rejected. The player quits with 100 energy and 48 time. |
| `test-save-resume.txt` | Collect the Master Key at F1-R2, save, move to F1-R1, then load. The player returns to F1-R2 with 99 energy, 49 time, 10 points, and the key in inventory. Trying to pick it up again is rejected. |

Every run writes `out/game_summary.txt`. The save/resume test also replaces `out/savegame.txt`. Run that test in a copy of the game folder if you want to keep your current save.
