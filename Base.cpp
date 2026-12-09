#include "Base.hpp"

Base::Base(int x, int y) : Tower(x, y)
{
    health = 6;
    baseHealth = 6;
    damage = 0;
    fireRate = 0;
    radius = 0;
    level = 1;
    pos.x = x;
    pos.y = y;
    rotation = 0;
    cooldown = 0.f;
}
void Base::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}
void Base::repair()
{
    health = baseHealth;
}
bool Base::isDestroyed() const
{
    return health <= 0;
}
