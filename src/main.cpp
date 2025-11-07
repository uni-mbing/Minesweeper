#include<Minesweeper.hpp>


int main(int argc, char** argv){
    Difficulty diff;

    if (argc == 2)
    {
        diff = string_to_Difficulty(argv[1]);

    } else {
        diff = EASY;
    }

    Minesweeper_Game game(diff);
    game.start_game();

    return 0;
}