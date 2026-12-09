#include "tower.hpp"
#include <cmath>

Tower::Tower(int x, int y)
{
    baseHealth = 100;
    health = baseHealth;
    damage = 10;
    fireRate = 1;
    radius = 150;
    level = 1;
    pos.x = x;
    pos.y = y;
    rotation = 0;
    cooldown = 0.f;
}

Tower::~Tower()
{
}

bool Tower::inRange(int targetX, int targetY) const
{
    int dx = targetX - pos.x;
    int dy = targetY - pos.y;
    return dx * dx + dy * dy <= radius * radius;
}


void Tower::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

void Tower::repair()
{
    health = baseHealth;
}

bool Tower::isDestroyed() const
{
    return health <= 0;
}

int Tower::getHealth() const { return health; }
int Tower::getBaseHealth() const { return baseHealth; }
int Tower::getDamage() const { return damage; }
int Tower::getFireRate() const { return fireRate; }
int Tower::getRadius() const { return radius; }
int Tower::getLevel() const { return level; }
sf::Vector2f Tower::getPos() const { return pos; }