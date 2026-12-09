#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/System/Vector2.hpp"
class Bullet
{
    protected:
    double speed;
    int damage;
    bool hasCollided;
    double rotation;
    sf::Vector2f mPos;
    public:
    Bullet(int x, int y, int dmg, double spd, double rot)
    {
        speed = spd;
        rotation = rot;
        damage = dmg;
        mPos.x = x;
        mPos.y = y;
    }
    void setSpeed(double s) {speed = s;}
    void setDamage(int d) {damage = d;}
    void collision() {hasCollided = true;}
};