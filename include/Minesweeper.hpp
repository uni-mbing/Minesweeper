#pragma once

#include <fmt/core.h>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <Bomb.hpp>
#include <vector>
#include <set>
#include <queue>
#include <random>
#include <algorithm>
#include <string>
#include <filesystem>
#include <chrono>
#include <thread>
#include <spdlog/spdlog.h>

enum Difficulty{EASY, MEDIUM, HARD, IMPOSSIBLE};

Difficulty string_to_Difficulty(std::string s);

std::string Difficulty_to_string(Difficulty diff);

class Minesweeper_Game{
public:
    int height, width, amount_bombs, mag_factor;
    int screen_height, screen_width;
    Difficulty diff;

    std::set<Bomb> bombs;
    std::set<Bomb> detected_bombs;
    std::set<Bomb> undetected_bombs;
    std::set<Bomb> suspected_bombs;
    std::set<Bomb> solved_entries;
    std::vector<std::vector<int>> surrounding_bombs;

    int bombs_left;
    int mistakes_made;
    bool running;
    bool finished;

    sf::RenderWindow* window;
    sf::Font* font;

    int font_size = 12;

    Minesweeper_Game(Difficulty diff_);
    ~Minesweeper_Game();

    void get_game_info();

    void draw_bombs();

    void draw_suspected_bombs();

    void draw_solved_entries();

    void draw_board();

    void draw_score();

    void draw();

    bool open_box(int x, int y);

    bool mark_bomb(int x, int y);

    bool unmark_bomb(int x, int y);

    bool adjacent_bomb(int x, int y);

    bool bomb_at(int x, int y);

    bool valid_entry(Bomb b);

    std::vector<Bomb> get_surrounding_entries(int x, int y);

    int get_bomb_count(int x,int y);

    void start_game();

    void game_finished();

    void restart_game();
private:
    void initialize_game();
};