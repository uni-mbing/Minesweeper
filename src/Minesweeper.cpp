#include<Minesweeper.hpp>

Difficulty string_to_Difficulty(std::string s){
    if(s == "EASY"){return Difficulty::EASY;}
    else if(s == "HARD"){return Difficulty::HARD;} 
    else if(s == "IMPOSSIBLE"){return Difficulty::IMPOSSIBLE;}
    else{return Difficulty::MEDIUM;}
}

std::string Difficulty_to_string(Difficulty diff){
    if(diff == Difficulty::EASY){return "EASY";}
    else if(diff == Difficulty::MEDIUM){return "MEDIUM";}
    else if(diff == Difficulty::HARD){return "HARD";} 
    else if(diff == Difficulty::IMPOSSIBLE){return "IMPOSSIBLE";}
    else{return "MEDIUM";}
}

Minesweeper_Game::Minesweeper_Game(Difficulty diff_){
    this->diff = diff_;
    if(diff_ == EASY){
        this->amount_bombs = 10;
        this->width = 9;
        this->height = 9;
    }
    else if(diff_ == MEDIUM){
        this->amount_bombs = 40;
        this->width = 16;
        this->height = 16;
    }
    else if(diff_ == HARD){
        this->amount_bombs = 99;
        this->width = 16;
        this->height = 30;
    }
    else if(diff_ == IMPOSSIBLE){
        this->amount_bombs = 400;
        this->width = 16;
        this->height = 30;
    }

    this->mag_factor = 30;
    this->screen_height = this->height * this->mag_factor + 100;
    this->screen_width = this->width * this->mag_factor;

    this->font = new sf::Font();
    if(std::filesystem::exists("/home/max/Documents/Code/C++/Minesweeper_C++/resources/Arial.ttf")){
        this->font->loadFromFile("/home/max/Documents/Code/C++/Minesweeper_C++/resources/Arial.ttf");
        spdlog::info("Font exists and successfully initialized!");
    }
    else{
        spdlog::info("Font not found");
    }

    // intitialize window
    this->window = new sf::RenderWindow(sf::VideoMode(this->screen_width, this->screen_height), "Minesweeper");

    this->initialize_game();
}

void Minesweeper_Game::initialize_game(){
    std::set<std::pair<int, int>> bombCoordinates;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distribX(0, this->width - 1);
    std::uniform_int_distribution<> distribY(0, this->height - 1);

    while (bombCoordinates.size() < this->amount_bombs) {
        int coordX = distribX(gen);
        int coordY = distribY(gen);
        bombCoordinates.insert({coordX, coordY}); 
    }

    for(std::pair<int, int> element: bombCoordinates){
        this->bombs.insert(Bomb(element.first, element.second));
    }

    this->undetected_bombs = this->bombs;
    this->bombs_left = this->bombs.size();
    this->mistakes_made = 0;

    spdlog::info("Created game with difficulty: {}, height: {}, width: {}", Difficulty_to_string(this->diff), this->height, this->width);
}


bool Minesweeper_Game::adjacent_bomb(int x, int y){
    if ((this->bombs.find(Bomb(x,y)) != this->bombs.end())){
        return true;
    }
    return false;
}

bool Minesweeper_Game::bomb_at(int x, int y){
    for(Bomb bomb: this->bombs){
        if(bomb.x == x && bomb.y == y){
            return true;
        }
    }
    return false;
}

bool Minesweeper_Game::valid_entry(Bomb b){
    return 0 <= b.x && b.x < this->width && 0 <= b.y && b.y < this->height;
}

std::vector<Bomb> Minesweeper_Game::get_surrounding_entries(int x, int y){
    std::set<std::pair<int, int>> adjacent_entries = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}};

    std::vector<Bomb> neighbors;

    for(std::pair<int, int> pair : adjacent_entries){
        int pos_x = x + pair.first;
        int pos_y = y + pair.second;
        Bomb b(pos_x, pos_y);

        if(this->valid_entry(b)){
            neighbors.push_back(b);
        }
    }

    return neighbors;

}

// returns count of surrounding bombs at location x, y
int Minesweeper_Game::get_bomb_count(int x, int y){

    int bomb_count = 0;

    std::vector<Bomb> neighbors = this->get_surrounding_entries(x,y);

    for(Bomb b : neighbors){
        if(this->bomb_at(b.x, b.y)){
            bomb_count++;
        }
    }

    return bomb_count;
}

void Minesweeper_Game::draw_bombs(){
    for(Bomb bomb: this->bombs){
        sf::RectangleShape rectangle(sf::Vector2f(this->mag_factor-1, this->mag_factor-1)); // Size: 200x100 pixels
        rectangle.setFillColor(sf::Color::Blue);              // Set the fill color to blue
        rectangle.setPosition((bomb.x * this->mag_factor), (bomb.y * this->mag_factor));  
        this->window->draw(rectangle);
    }
}

void Minesweeper_Game::draw_suspected_bombs(){
    for(Bomb bomb: this->suspected_bombs){
        sf::RectangleShape rectangle(sf::Vector2f(this->mag_factor-1, this->mag_factor-1)); // Size: 200x100 pixels
        rectangle.setFillColor(sf::Color::Red);              // Set the fill color to blue
        rectangle.setPosition((bomb.x * this->mag_factor), (bomb.y * this->mag_factor));  
        this->window->draw(rectangle);
    }
}

void Minesweeper_Game::draw_solved_entries(){
    for(Bomb bomb: this->solved_entries){
        sf::RectangleShape rectangle(sf::Vector2f(this->mag_factor-1, this->mag_factor-1)); // Size: 200x100 pixels
        rectangle.setFillColor(sf::Color::White);              // Set the fill color to blue
        rectangle.setPosition((bomb.x * this->mag_factor), (bomb.y * this->mag_factor));  
        this->window->draw(rectangle);

        if(this->get_bomb_count(bomb.x, bomb.y) > 0){
            // Create a text object
            sf::Text text;
            text.setFont(*this->font);                    // Set the font
            text.setString(std::to_string(get_bomb_count(bomb.x, bomb.y)));        // Set the text string
            text.setCharacterSize(this->font_size * 2 );             // Set the character size (in pixels)
            text.setFillColor(sf::Color::Black);   // Set the text color
            text.setPosition((bomb.x * this->mag_factor), (bomb.y * this->mag_factor));            // Set the position to (200, 300)
            this->window->draw(text);
        }
    }
}

void Minesweeper_Game::draw_board(){
    sf::VertexArray boundry_lines(sf::Lines, 4*2);
    //top line
    boundry_lines[0].position = sf::Vector2f(1,1);
    boundry_lines[0].color = sf::Color::White;
    boundry_lines[1].position = sf::Vector2f(this->width * this->mag_factor, 1);
    boundry_lines[1].color = sf::Color::White;

    // bottom line
    boundry_lines[2].position = sf::Vector2f(1, this->height * this->mag_factor);
    boundry_lines[2].color = sf::Color::White;
    boundry_lines[3].position = sf::Vector2f(this->width * this->mag_factor, this->height * mag_factor);
    boundry_lines[3].color = sf::Color::White;

    //left line
    boundry_lines[4].position = sf::Vector2f(1,1);
    boundry_lines[4].color = sf::Color::White;
    boundry_lines[5].position = sf::Vector2f(1, this->height * mag_factor);
    boundry_lines[5].color = sf::Color::White;

    // right line
    boundry_lines[6].position = sf::Vector2f(this->width * this->mag_factor, 1);
    boundry_lines[6].color = sf::Color::White;
    boundry_lines[7].position = sf::Vector2f(this->width * this->mag_factor, this->height * mag_factor);
    boundry_lines[7].color = sf::Color::White;

    // // draw vertical lines
    sf::VertexArray vertical_lines(sf::Lines, this->width * 2);
    for(int i = 1; i < this->width; i++){
        vertical_lines[(i-1)*2].position = sf::Vector2f(i * this->mag_factor, 1);
        vertical_lines[(i-1)*2].color = sf::Color::White;
        vertical_lines[(i-1)*2+1].position = sf::Vector2f(i * this->mag_factor, this->height * mag_factor-1);
        vertical_lines[(i-1)*2+1].color = sf::Color::White;
    }

    sf::VertexArray horizontal_lines(sf::Lines, this->height * 2);
    for(int i = 1; i < this->height; i++){
        horizontal_lines[(i-1)*2].position = sf::Vector2f(1, i * this->mag_factor);
        horizontal_lines[(i-1)*2].color = sf::Color::White;
        horizontal_lines[(i-1)*2+1].position = sf::Vector2f(this->width * this->mag_factor - 1, i * this->mag_factor);
        horizontal_lines[(i-1)*2+1].color = sf::Color::White;
    }


    // draw boundry lines on board
    this->window->draw(boundry_lines);
    this->window->draw(vertical_lines);
    this->window->draw(horizontal_lines);
}

void Minesweeper_Game::draw_score(){
    // Create a text object
    sf::Text bombs_left_text;
    bombs_left_text.setFont(*this->font);                    // Set the font
    bombs_left_text.setString(std::to_string(this->bombs_left));        // Set the bombs_left_text string
    bombs_left_text.setCharacterSize(this->font_size * 2 );             // Set the character size (in pixels)
    bombs_left_text.setFillColor(sf::Color::White);   // Set the bombs_left_text color
    bombs_left_text.setPosition((this->screen_width / 3), ((this->screen_height - this->height * this->mag_factor)/2 + this->height * this->mag_factor));  
              // Set the position to (200, 300)

    sf::Text mistakes_made_text;
    mistakes_made_text.setFont(*this->font);                    // Set the font
    mistakes_made_text.setString(std::to_string(this->mistakes_made));        // Set the mistakes_made_text string
    mistakes_made_text.setCharacterSize(this->font_size * 2 );             // Set the character size (in pixels)
    mistakes_made_text.setFillColor(sf::Color::White);   // Set the mistakes_made_text color
    mistakes_made_text.setPosition((2 * this->screen_width / 3), ((this->screen_height - this->height * this->mag_factor)/2 + this->height * this->mag_factor));

    this->window->draw(bombs_left_text);
    this->window->draw(mistakes_made_text);
}

void Minesweeper_Game::draw(){
    this->window->clear(sf::Color::Black);
    // draw_bombs();
    draw_board();
    draw_suspected_bombs();
    draw_solved_entries();
    draw_score();
    this->window->display();
}

bool elementExists(std::deque<Bomb> q, Bomb element) {
    while (!q.empty()) {
        if (q.front() == element) {
            return true; // Element found
        }
        q.pop_front(); // Remove the front element and continue checking
    }
    return false; // Element not found
}

bool Minesweeper_Game::open_box(int x, int y){
    if((this->bombs.find(Bomb(x,y)) != this->bombs.end())){
        spdlog::info("Bomb found, game over");
        this->mistakes_made++;
        return true;
    }
    else if((this->solved_entries.find(Bomb(x, y)) != this->solved_entries.end())){
        spdlog::info("Box already opened");
        return true;
    }
    else if(this->get_bomb_count(x,y) > 0){
        this->solved_entries.emplace(Bomb(x,y));
        return true;
    }
    else{
        std::deque<Bomb> zero_entries;
        zero_entries.push_back(Bomb(x,y));
        this->solved_entries.emplace(Bomb(x,y));

        while(!zero_entries.empty()){
            Bomb top = zero_entries.front();
            zero_entries.pop_front();

            for(Bomb neighbor : this->get_surrounding_entries(top.x, top.y)){
                if(!this->bomb_at(neighbor.x, neighbor.y)){
                    if(this->solved_entries.find(neighbor) == this->solved_entries.end()){
                        if(this->get_bomb_count(neighbor.x, neighbor.y) == 0){
                            zero_entries.push_back(neighbor);
                        }
                        this->solved_entries.emplace(neighbor);
                    }
                }
            }
        }
        return true;
    }
}

bool Minesweeper_Game::mark_bomb(int x, int y){
    Bomb b(x,y);
    if((this->bombs.find(b) != this->bombs.end())){
        this->undetected_bombs.erase(b);
        this->detected_bombs.insert(b);
        bombs_left--;
    }
    spdlog::info("Mark bomb at: x:{}, y:{}, Bombs left:{}",x, y, bombs_left);
    this->suspected_bombs.insert(b);
    return true;
}

bool Minesweeper_Game::unmark_bomb(int x, int y){
    Bomb b(x,y);
    if((this->bombs.find(b) != this->bombs.end())){
        this->undetected_bombs.insert(b);
        this->detected_bombs.erase(b);
        bombs_left++;
    }
    this->suspected_bombs.erase(b);
    spdlog::info("Unmark bomb at: x:{}, y:{}, Bombs left:{}",x, y, bombs_left);
    return true;
}

void Minesweeper_Game::game_finished(){
    if(this->undetected_bombs.empty() && !this->finished){
        this->finished = true;
        spdlog::info("Won, no more bombs!!!");
    }
}


// initialize main while loop for game
void Minesweeper_Game::start_game(){
    spdlog::info("Starting game");

    spdlog::info("Test, {}", 42);

    while(window->isOpen()) {
        sf::Event event;
        while(window->pollEvent(event)) {
            if (event.type == sf::Event::Closed){
                window->close();
                running = false;
                finished = true;
            }

            // Check for mouse button release
            if (event.type == sf::Event::MouseButtonReleased && !finished){
                int box_x = event.mouseButton.x / this->mag_factor;
                int box_y = event.mouseButton.y / this->mag_factor;

                if (event.mouseButton.button == sf::Mouse::Right) {
                    if((this->suspected_bombs.find(Bomb(box_x, box_y)) != this->suspected_bombs.end())){
                        spdlog::info("Unmrking bomb at x:{}, y:{}", box_x, box_y);
                        this->unmark_bomb(box_x, box_y);
                    }
                    else{
                        spdlog::info("Marking bomb at x:{}, y:{}", box_x, box_y);
                        this->mark_bomb(box_x, box_y);
                    }
                }
                if(event.mouseButton.button == sf::Mouse::Left) {
                    spdlog::info("Opening box at x:{}, y:{}", box_x, box_y);
                    this->finished = !this->open_box(box_x, box_y);
                }
            }
            this->game_finished();
        }
        draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    spdlog::info("Exiting Game");
    return;
}

// restart and initialize new game
void Minesweeper_Game::restart_game(){
    return;
}

// Destruktor to clean up
Minesweeper_Game::~Minesweeper_Game() {
    delete this->window;
    delete this->font;
}