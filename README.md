# Gen5-Battle-RE

Reverse engineering the battle system of Generation 5 Pokemon single battles, as a terminal-based simulator written in C++.

## Status

The data model is in place. Running the program prints every Pokemon in the Pokedex with its typing and level 100 stats.

Implemented:

- All 649 species (default forms) with Gen 5 typing, base stats, abilities and weight
- Stat calculation from level, nature, IVs and EVs, with validation of each set
- Stat stages, HP, non-volatile status conditions, volatile state and switching out
- Moves with PP and PP Ups

Not yet implemented:

- Turn order, damage calculation and move effects
- Ability and item effects
- A move database (the demo gives every Pokemon Pound)
- Interactive play

## Requirements

- CMake 3.20 or newer
- A C++20 compiler
- Python 3, only to regenerate the Pokedex data

## Build and run

From the repository root:

```sh
cmake -S . -B build
cmake --build build
./build/battle_sim
```

Sample output:

```
#001 Bulbasaur Lv. 100 [Grass/Poison] HP 231 Atk 134 Def 134 SpA 166 SpD 166 Spe 126
#002 Ivysaur Lv. 100 [Grass/Poison] HP 261 Atk 160 Def 162 SpA 196 SpD 196 Spe 156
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
| `src/main.cpp` | `battle_sim` entry point |
| `tests/pokemon_test.cpp` | Tests |
| `tools/generate_pokedex.py` | Pokedex generator |

## Regenerating the Pokedex

`src/pokedex_data.cpp` is generated from the [PokeAPI](https://github.com/PokeAPI/pokeapi) CSV files. To rebuild it, clone PokeAPI and point the script at its `data/v2/csv` directory:

```sh
python3 tools/generate_pokedex.py <path-to-pokeapi>/data/v2/csv src/pokedex_data.cpp
```

## License

[MIT](LICENSE)
