#pragma once

class Bomb{
public:
    int x, y;

    Bomb(int x_, int y_);

        // Benutzerdefinierter Vergleichsoperator für std::set
    bool operator<(const Bomb& other) const;
    bool operator==(const Bomb& other) const;
};