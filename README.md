# Noah's Ark

Francisco Cisneros | CIS 142 Final Project

Noah's Ark is a C++ terminal game where you take care of the animals on the ark. Your goal is to survive 36 months without losing any species or its ability to reproduce.

## How to play

You start with 12 animals, one male and one female of each species, all 0 months old. The ark can hold up to 50 animals.

Each turn ages the animals by one month. Females give birth at the following intervals, as long as there is room on the ark:

| Animals | Reproduction |
| --- | --- |
| Cat and dog | Every 12 months |
| Goldfish and shark | Every 6 months |
| Eagle and parakeet | Every 9 months |

Newborns start at 0 months. Animals can die, and losing the last male or female of any species ends the game.

## Extra features

- **Health:** Animals can be healthy, sick or critical. Use medical supplies to improve their health one level at a time.
- **Resources:** Each animal needs one food unit per month. Supplies are replenished monthly, and you can trade one medical supply for 10 food units.
- **Random events:** Storms, illness and recovered supplies can affect your journey.
- **Statistics:** Check population, vulnerable species, event history and your score.
- **Interface:** ASCII welcome screen, main menu, instructions, colors and a capacity bar.

Check your animals and supplies before advancing each month. You can save your progress and load it later, even after closing the game. There is one save slot.

## Compile and run

Requires a C++11 compiler. No external libraries are needed.

```bash
g++ -std=c++11 main.cpp Animal.cpp Ark.cpp Game.cpp -o noahs_ark
./noahs_ark
```

The `Animal`, `Ark` and `Game` files handle the animals, simulation and menus, respectively. Optional simulation tests are in `tests/`.
