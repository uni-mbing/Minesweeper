add_executable(Minesweeper main.cpp)

add_library(Minesweeper_Game ${ROOT_DIR}/src/Minesweeper.cpp ${ROOT_DIR}/include/Minesweeper.hpp)
add_library(Bomb ${ROOT_DIR}/src/Bomb.cpp ${ROOT_DIR}/include/Bomb.hpp)

target_link_libraries(Minesweeper_Game SDL2::SDL2 sfml-system sfml-graphics sfml-window sfml-audio fmt::fmt spdlog::spdlog Bomb ${SDL2_TTF_LIBRARIES})
target_link_libraries(Minesweeper fmt::fmt Minesweeper_Game Bomb)
