#include "Wall.hpp"

Wall::Wall(int x, int y) : Tower(x, y)
{
    baseHealth = 12;
    health = baseHealth;
    damage = 0;
    targets = 0;
}
