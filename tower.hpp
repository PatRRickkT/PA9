#ifndef TOWER_HPP
#define TOWER_HPP
#include "SFML/System/Vector2.hpp"


class Tower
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
    Tower(int x, int y);
    virtual ~Tower();


    bool inRange(int targetX, int targetY) const;

    void takeDamage(int amount);
    void repair();
    bool isDestroyed() const;

    int getHealth() const;
    int getBaseHealth() const;
    int getDamage() const;
    int getFireRate() const;
    int getRadius() const;
    int getLevel() const;
    sf::Vector2f getPos() const;

    void updateCooldown(float dt);
    bool isReady() const;
    void startCooldown();
};

#endif