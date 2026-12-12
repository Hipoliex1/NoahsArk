# Noah's Ark

**Survival & Management Simulator** — CIS 142 Programming Assignment #10  
Francisco Cisneros | December 11, 2026

A turn-based C++ console game about managing six animal species aboard Noah's ark. Keep the population alive and able to reproduce for 36 months while managing food, health and the ark's capacity.

## Build and run

Requirements: a C++11-compatible compiler and the standard library. No external packages are required. From the directory containing the source files:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp Animal.cpp Ark.cpp Game.cpp -o noahs_ark
./noahs_ark
```

ANSI colors are enabled automatically in compatible Unix-like terminals. Use `./noahs_ark --no-color` for plain text, `./noahs_ark --color` to force colors, or `./noahs_ark --compact` for the short welcome title. Narrow terminals automatically use the compact title. Screen clearing is used only for interactive, compatible Unix-like terminals. On Windows with MinGW, use `-o noahs_ark.exe` and run `noahs_ark.exe` (or `.\noahs_ark.exe` in PowerShell).

## How to play

Press Enter at the ASCII-art welcome screen. The main menu offers **New game**, **Load game**, **How to play**, and **Exit**. A new game always starts at month zero; loading resumes your existing save. In a session:

1. **Let another month pass** — age animals, replenish and consume resources, update health, process deaths and births, and roll a special event.
2. **Check inventory** — list every animal with its species, sex, age and health.
3. **Quit** — return to the main menu, with the option to save or discard progress.
4. **Manage animals** — choose an animal number to improve its health with medicine; enter 0 to return.
5. **Check resources** — view food needs and optionally trade medicine for food; enter 0 to return.
6. **View statistics and history** — see population by species and sex, alerts, counts, score and all recorded events.
7. **Save game** — write the current state to `ark_save.txt`, confirming before overwriting an existing save.
8. **Load game** — restore the saved state after confirming.

Only option 1 advances time. Treatments and trades do not advance time, but consume limited supplies. After victory or defeat, the simulation stops and a final report is shown. You can inspect the inventory or history, save the final state, or return to the main menu to start or load another game.

## Foundation specifications

| Category | Species | Reproduction interval |
|---|---|---|
| Mammals | Cat, Dog | 12 months |
| Fish | Goldfish, Shark | 6 months |
| Birds | Eagle, Parakeet | 9 months |

- The game begins at month zero with one male and one female of each species (12 healthy animals, all zero months old).
- Each existing animal ages one month per turn. Every surviving female produces one newborn of the same species at positive multiples of her reproduction interval. The newborn sex is chosen with equal probability, and its age starts at zero. Births are not queued if capacity prevents them.
- The ark holds at most 50 animals. The program checks available capacity before every birth.
- A species is extinct if no animals of that species remain. It cannot reproduce if either sex is missing. The game ends immediately upon either condition, before any later births.
- Victory is reaching month 36 with all six species present and with at least one male and one female of each. This interpretation permits individual deaths, as the updated assignment explicitly allows animals to die.
- Save/load preserves the month, all animals, health, food, medicine, counters, event history and random engine state. Malformed files and inconsistent initial populations are rejected without changing the active game.

## Extra Features

| Feature | How it enhances gameplay |
|---|---|
| Three health states | Healthy, Sick and Critical make danger visible before a possible death. |
| Treatment | Spend one medical supply to improve one animal by one health level. |
| Food management | Food is limited; inadequate feeding harms animals. |
| Medical supplies and trading | Exchange one medical supply for ten food units, balancing health against hunger. |
| Random monthly events | Storms, recovered food, extra medical supplies and illnesses change conditions. |
| Vulnerability warnings | Identify species with only one remaining animal of either sex. |
| Species statistics | Male, female and total counts, plus breeding status, support decisions. |
| Event history | Track births, deaths, treatments, health transitions and resource events. |
| Final score and summary | Reward survival, population and remaining supplies while penalizing deaths. |
| Console dashboard | ASCII welcome banner, main menu, main-menu help, compact dashboard, grouped warnings, capacity bar, statistics, and optional colors. |

### Balancing rules (project design decisions)

The game starts with 100 food units and 8 medical supplies. Each month adds 40 food and 2 medicine up to storage limits of 150 and 12. Every animal present at the start of the month needs one food unit; feeding order is randomized. Newborns first consume food the following month. If a shortage occurs, unfed animals worsen one health level; an already critical unfed animal has a 50% chance of death.

Fed healthy animals have a 2% monthly chance of becoming sick. Fed sick animals have a 25% chance of becoming critical and a 15% chance of recovering. Fed critical animals have a 30% chance of dying and a 10% chance of improving to sick. All other outcomes leave health unchanged. A 25% monthly chance of a special event follows births; the four equally likely events are a storm (up to 15 food lost), recovered food (up to 20 gained), medical supplies (up to 2 gained), or illness affecting a randomly selected animal. Health does not directly prevent a surviving female from reproducing, preserving the assignment's breeding schedule.

Score = max(0, 100 x month + 10 x population + food + 5 x medicine - 20 x deaths).

Strategy: treat critical animals first, especially those that are the only remaining male or female of their species. Treat sick animals before they deteriorate and reserve medicine for vulnerable species. Monitor food as the ark fills. Trade supplies if food runs low.

## Project structure

| File | Responsibility |
|---|---|
| `main.cpp` | Starts the game; optional color and compact title arguments. |
| `Animal.h` / `Animal.cpp` | Abstract Animal base class, Mammal/Bird/Fish derived classes, health and reproduction behavior. |
| `Ark.h` / `Ark.cpp` | Population, monthly simulation, resources, game conditions, and state serialization. |
| `Game.h` / `Game.cpp` | Menus, input validation, presentation, file handling and game controller. |

The project demonstrates encapsulation, inheritance, polymorphism through a vector of owning base-class pointers, constructors, a virtual destructor, enumerations, loops, functions, and file streams. `std::unique_ptr` automatically releases animal objects when they are removed or the game ends. A virtual reproduction method selects each animal category's interval without duplicating monthly simulation code.

The save file is a versioned plain-text format. Each animal record contains species, sex (0 male, 1 female), age and health (0 healthy, 1 sick, 2 critical). The random engine and event history follow the records. Saves are local and excluded from Git. A temporary file protects the old save from partial writes; a backup may be used on platforms that cannot overwrite a file by renaming.

## Verification

The project was checked with GCC using `-std=c++11 -Wall -Wextra -Wpedantic -Werror`. Controlled checks covered initial inventory, all six reproduction intervals, monthly aging, newborn age, capacity, immediate defeat, victory, treatment, resource trading, save/load round trips (including the random sequence), and rejection of malformed saves. The console was also exercised with invalid menu input and saving/reloading.

A simulation experiment used 100 deterministic seeds with a strategy of treating critical and sick animals and trading for food when necessary. All 100 reached month 36; only 9 of 100 unattended simulations won. This is a limited test of the chosen balance, not a guarantee of victory in every random game.

### Version 2 interface verification

The original simulation files are unchanged. Version 2 was rebuilt with the same strict compiler flags and passed the original engine regression checks. Console tests also covered the welcome screen, both banner sizes (including automatic selection in simulated 50- and 100-column terminals), help, missing/invalid saves, starting and restarting a game, inventory, advancing time, saving and reloading, canceling quit, returning to the main menu, EOF and exit. The existing `NOAHS_ARK_V1` save format is unchanged. The automatic terminal display behavior was tested on Linux, not Windows.

### Version 2.1 review

Version 2.1 keeps the simulation rules and save format. It clarifies the age display, requests confirmation before overwriting a save, rejects inconsistent month-zero populations, and avoids moving an existing save target if replacement fails on Unix-like systems.

The optional engine regression tests are in `tests/test_simulation.cpp`. To reproduce them from the project directory:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror -I. tests/test_simulation.cpp Animal.cpp Ark.cpp -o test_simulation
./test_simulation
```

These tests use controlled scenarios and fixed seeds to exercise the simulation. Version 2.1 also passed a Linux run with address and undefined-behavior sanitizers and console checks for save overwrite confirmation, cancellation, loading, invalid input, and failed file replacement. Windows has not been tested. Save validation is not designed as an anti-cheat system.
