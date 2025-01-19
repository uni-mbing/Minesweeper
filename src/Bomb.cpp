#include<Bomb.hpp>

Bomb::Bomb(int x_, int y_) : x(x_), y(y_) {}

bool Bomb::operator<(const Bomb& other) const{
    // Zuerst nach x sortieren, dann nach y
    if (x != other.x)
    {
        return x < other.x;
    }
    return y < other.y;
}
bool Bomb::operator==(const Bomb& other) const{
    return (x == other.x && y == other.y);
}
