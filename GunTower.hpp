#ifndef GUNTOWER_HPP
#define GUNTOWER_HPP

#include "tower.hpp"

// Shoots one enemy at a time for 2 damage.
class GunTower : public Tower
{
    public:
    GunTower(int x, int y);
};

#endif
