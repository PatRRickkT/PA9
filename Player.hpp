#pragma once
#include <vector>
#include <string>
using namespace std;


struct Player
{
    string name = "Guest";
    bool guest = true;
    int xp = 0;
    int kills = 0;
    bool gameOver = false;

};

struct Account
{
    string name;
    string passwowrd;
    int bestXP;
    int games = 0;
};

class AccountStore
{
    string filename;
    vector<Account> accounts;

    static void checkName(const string& n); 
    Account* find(const string& n);
    void load();                            
    void save() const;                      

public:
    explicit AccountStore(const string& file);

    void registerUser(const string& name, const string& pw);

    Account login(const string& name, const string& pw);

    void recordScore(const Player& p);

    void show();

    vector<Account> leaderboard() const;
};