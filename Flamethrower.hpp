#ifndef FLAMETHROWER_HPP
#define FLAMETHROWER_HPP

#include "tower.hpp"

// Hits up to 3 enemies at once for 1 damage each.
class Flamethrower : public Tower
{
    public:
    Flamethrower(int x, int y);
};

#endif
