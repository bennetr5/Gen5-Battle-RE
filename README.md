# Gen5-Battle-RE

Reverse engineering the battle system of Generation 5 Pokemon single battles, as a terminal-based simulator written in C++.

## Status

The data model is in place. Running the program starts a prompt where you can create Pokemon.

Implemented:

- All 649 species (default forms) with Gen 5 typing, base stats, abilities and weight
- Stat calculation from level, nature, IVs and EVs, with validation of each set
- Stat stages, HP, non-volatile status conditions, volatile state and switching out
- Moves with PP and PP Ups
- All 559 moves with Gen 5 values, and each species' BW/B2W2 learnset (including pre-evolution moves)
- Learnset checks when building a Pokemon
- `/create`, `/createdpokemon`, `/removepokemon`, `/dex` and `/moves` commands

Not yet implemented:
- Battle System
- Turn order, damage calculation and move effects
- Ability and item effects
- Interactive play

## Requirements

- CMake 3.20 or newer
- A C++20 compiler
- The readline or libedit development library (included with macOS developer tools)
- Python 3, only to regenerate the data tables

## Build and run

From the repository root:

```sh
cmake -S . -B build
cmake --build build
./build/battle_sim
```

At the prompt, create a Pokemon with a level (1-100) and one to four moves it can learn:

```
/create <pokemon> <level> <move1> [move2] [move3] [move4]
```

Names ignore case, spaces and punctuation, so `"Dragon Claw"`, `dragon-claw` and `dragonclaw` all work. Names with spaces need quotes. The Nidorans are `nidoran-f` and `nidoran-m`. `/dex` lists every Pokemon with its type and base stats. `/moves <pokemon>` lists the moves a Pokemon can learn. Each created Pokemon gets its own ID, so several of the same species can be told apart. `/createdpokemon` lists them and `/removepokemon <pkmnID>` removes one. They are kept until you exit. Enter `/quit` to exit.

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
| `include/gen5/command.hpp`, `src/command.cpp` | All prompt commands |
| `src/main.cpp` | `battle_sim` prompt |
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
