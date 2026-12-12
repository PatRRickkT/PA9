#pragma once

#include <SFML/Graphics.hpp>
#include "Player.hpp"

enum class GameMode { SinglePlayer, Coop, Infinite };


enum class GameResult
{
    BackToMenu, 
    Quit       
};
GameResult runGame(sf::RenderWindow& window, sf::Font& font, AccountStore& store, Player& player, GameMode mode);