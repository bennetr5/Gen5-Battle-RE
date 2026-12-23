# Gen5-Battle-RE

Reverse engineering the battle system of Generation 5 Pokemon single battles, as a terminal-based simulator written in C++.

## Status

The data model is in place. Running the program prints every Pokemon in the Pokedex with its typing and level 100 stats, and
and a randomized moveset from the Pokemon's learnset

Implemented:

- All 649 species (default forms) with Gen 5 typing, base stats, abilities and weight
- Stat calculation from level, nature, IVs and EVs, with validation of each set
- Stat stages, HP, non-volatile status conditions, volatile state and switching out
- Moves with PP and PP Ups
- All 559 moves with Gen 5 values, and each species' BW/B2W2 learnset (including pre-evolution moves)
- Learnset checks when building a Pokemon

Not yet implemented:
- Battle System
- Turn order, damage calculation and move effects
- Ability and item effects
- Interactive play

## Requirements

- CMake 3.20 or newer
- A C++20 compiler
- Python 3, only to regenerate the data tables

## Build and run

From the repository root:

```sh
cmake -S . -B build
cmake --build build
./build/battle_sim
```

Sample output (moves are random on each run):

```
#132 Ditto Lv. 100 [Normal] HP 237 Atk 132 Def 132 SpA 132 SpD 132 Spe 132 Moveset Transform
```

## Tests

After building:

```sh
ctest --test-dir build --output-on-failure
```

## Project layout

| Path | Contents |
| --- | --- |
| `include/gen5/types.hpp` | Enums and ID types (types, stats, natures, status) |
| `include/gen5/move.hpp`, `src/move.cpp` | Move data and PP tracking |
| `include/gen5/pokemon.hpp`, `src/pokemon.cpp` | Species, sets and in-battle Pokemon state |
| `include/gen5/pokedex.hpp`, `src/pokedex_data.cpp` | Species table (generated) |
| `include/gen5/movedex.hpp`, `src/movedex.cpp` | Move and learnset lookup |
| `src/movedex_data.cpp` | Move and learnset tables (generated) |
| `src/main.cpp` | `battle_sim` entry point |
| `tests/pokemon_test.cpp` | Tests |
| `tools/generate_pokedex.py` | Pokedex generator |
| `tools/generate_movedex.py` | Movedex generator |

## Regenerating the data

`src/pokedex_data.cpp` and `src/movedex_data.cpp` are generated from the [PokeAPI](https://github.com/PokeAPI/pokeapi) CSV files. To rebuild them, clone PokeAPI and point the scripts at its `data/v2/csv` directory:

```sh
python3 tools/generate_pokedex.py <path-to-pokeapi>/data/v2/csv src/pokedex_data.cpp
python3 tools/generate_movedex.py <path-to-pokeapi>/data/v2/csv src/movedex_data.cpp
```

## License

[MIT](LICENSE)
