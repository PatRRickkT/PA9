#ifndef BASE_HPP
#define BASE_HPP
#include "SFML/System/Vector2.hpp"
#include "tower.hpp"

class Base : public Tower
{
    protected:
    int health;
    int baseHealth;
    int damage;
    int fireRate;      // shots per second
    int radius;        // range in pixels
    int level;
    sf::Vector2f pos;
    double rotation;    // angle in degrees
    float cooldown;    // seconds until the tower can shoot again
    int targets;
    public: 
    Base(int x, int y);
    void takeDamage(int amount);
    void repair();
    bool isDestroyed() const;
};

#endif