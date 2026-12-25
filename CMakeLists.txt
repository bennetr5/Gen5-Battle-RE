cmake_minimum_required(VERSION 3.20)
project(Gen5BattleSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(gen5 src/command.cpp src/move.cpp src/movedex.cpp src/movedex_data.cpp
                 src/pokedex_data.cpp src/pokemon.cpp)
target_include_directories(gen5 PUBLIC include)
target_compile_options(gen5 PRIVATE -Wall -Wextra -Wpedantic)

add_executable(battle_sim src/main.cpp)
find_library(READLINE_LIBRARY NAMES readline edit REQUIRED)
target_link_libraries(battle_sim PRIVATE gen5 ${READLINE_LIBRARY})

enable_testing()
add_executable(pokemon_test tests/pokemon_test.cpp)
target_link_libraries(pokemon_test PRIVATE gen5)
add_test(NAME pokemon_test COMMAND pokemon_test)
