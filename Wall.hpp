#ifndef WALL_HPP
#define WALL_HPP

#include "tower.hpp"

// Blocks enemies. Doesn't shoot.
class Wall : public Tower
{
    public:
    Wall(int x, int y);
};

#endif
