#pragma once
#include <string>
#include <vector>

// Keeps asking until the player enters a number between lo and hi.
// Throws std::runtime_error if the input stream closes.
int readChoice(const std::string& prompt, int lo, int hi);

// The player for the current game. Created at sign in, filled in by the game code.
struct Player
{
    std::string name = "Guest";   // username, or "Guest" if they did not sign in
    bool guest = true;            // guests can play but their score is not saved
    int xp = 0;                   // updated by the game code when enemies die / XP is spent
    int kills = 0;                // updated by the game code when enemies die
    bool gameOver = false;        // set to true by the game code when the base is destroyed

    // Leaderboard score. Change the formula here if the team decides on a different one.
    int score() const
    {
        return kills * 10 + xp;
    }
};

// One saved account (one line in players.txt):
// name|password|bestScore|bestXP|bestKills|games
struct Account
{
    std::string name;
    std::string password;
    int bestScore = 0;
    int bestXP = 0;
    int bestKills = 0;
    int games = 0;
};

// Reads and writes players.txt. Handles creating accounts, sign in, saving the
// best infinite mode score per player, and showing the leaderboard.
class AccountStore
{
    std::string filename;
    std::vector<Account> accounts;

    static void checkName(const std::string& n); // Rules for a new username
    Account* find(const std::string& n);         // nullptr if there is no such user
    void load();                                 // Reads the whole file into memory
    void save() const;                           // Writes every account back to the file

public:
    explicit AccountStore(const std::string& file);

    // Creates a new account. Throws std::invalid_argument if the name or password is not allowed.
    void registerUser(const std::string& name, const std::string& pw);

    // Checks the username and password. Returns the saved account or throws std::runtime_error.
    Account login(const std::string& name, const std::string& pw);

    // Saves the player's result after an infinite mode game. Guests are not saved.
    void recordScore(const Player& p);

    // Prints every player who has played, highest score first.
    void show();
};
