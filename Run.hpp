#pragma once
#include "UserLogin.hpp"

// GAME LOOP
// Console main menu: sign in, pick a mode, play, and show the leaderboard.
class Run
{
    AccountStore store{ "players.txt" };

    static const int WAVES_IN_PLAY_MODE = 3;

    // Sign in screen. The player picks sign in, create account, or guest.
    // Loops until they get through, so a wrong password just asks again.
    Player signIn();

    // The game loop for one game. infinite = false plays 3 waves, true keeps going until game over.
    void gameLoop(Player& player, bool infinite);

public:
    // Main menu loop. Runs until the player picks Exit.
    void start();
};
