// GAME LOOP
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Run
{
    AccountStore store{ "players.txt" };

    static const int WAVES_IN_PLAY_MODE = 3;

    // Sign in screen. The player picks sign in, create account, or guest.
    // Loops until they get through, so a wrong password just asks again.
    Player signIn()
    {
        while (true)
        {
            try
            {
                int c = readChoice("\n1) Sign in  2) Create account  3) Guest\n> ", 1, 3);
                Player p;
                if (c == 3)
                {
                    return p;
                }
                string user;
                string pw;
                cout << "Username: ";
                cin >> user;
                cout << "Password: ";
                cin >> pw;
                if (!cin)
                {
                    throw runtime_error("Input stream closed");
                }
                if (c == 2)
                {
                    store.registerUser(user, pw);
                }
                Account a = store.login(user, pw);
                p.name = a.name;
                p.guest = false;
                cout << "Welcome, " << a.name << "! Best score: " << a.bestScore << "\n";
                return p;
            }
            catch (const invalid_argument& e)
            {
                cout << "  ! " << e.what() << "\n";
            }
            catch (const runtime_error& e)
            {
                if (cin.eof())
                {
                    throw;
                }
                cout << "  ! " << e.what() << "\n";
            }
        }
    }

    // The game loop for one game. infinite = false plays 3 waves, true keeps going until game over.
    void gameLoop(Player& player, bool infinite)
    {
        // Map generation goes here: two mob tunnel spawn points, and the base placement.

        for (int wave = 1; !player.gameOver && (infinite || wave <= WAVES_IN_PLAY_MODE); ++wave)
        {
            // Between waves goes here: spend XP on new towers and upgrades.

            // The wave goes here: enemies spawn from the two tunnels and follow the path,
            // towers and enemies damage each other by rate of fire.
            // When an enemy dies, add its XP to player.xp and increase player.kills.
            // If the base loses all its health, set player.gameOver = true.

            cout << "\nWave " << wave << " finished.\n";

            // Temporary: lets the player end an infinite game until the base logic above
            // can set player.gameOver. Remove this when it can.
            if (infinite)
            {
                int c = readChoice("1) Next wave  2) Quit\n> ", 1, 2);
                if (c == 2)
                {
                    player.gameOver = true;
                }
            }
        }

        cout << "\nGame over. Kills: " << player.kills << "  XP: " << player.xp
            << "  Score: " << player.score() << "\n";

        // The leaderboard only counts infinite mode.
        if (infinite)
        {
            try
            {
                store.recordScore(player);
            }
            catch (const exception& e)
            {
                cout << "Could not save score: " << e.what() << "\n";
            }
        }
    }

public:
    // Main menu loop. Runs until the player picks Exit.
    void start()
    {
        bool running = true;
        while (running)
        {
            try
            {
                cout << "\n===== TOWER DEFENSE =====\n1) Play\n2) Leaderboard\n3) Exit\n";
                int c = readChoice("> ", 1, 3);
                if (c == 1)
                {
                    Player player = signIn();
                    bool infinite = readChoice("\n1) Play (3 waves)  2) Infinite mode\n> ", 1, 2) == 2;
                    gameLoop(player, infinite);
                }
                else if (c == 2)
                {
                    store.show();
                }
                else
                {
                    running = false;
                }
            }
            catch (const exception& e)
            {
                cout << "Error: " << e.what() << "\n";
                if (cin.eof())
                {
                    running = false;
                }
            }
        }
        cout << "Goodbye!\n";
    }
};