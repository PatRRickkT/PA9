#include "Player.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

//Claude did

namespace
{
    // Usernames are not case sensitive ("Bob" and "bob" are the same account)
    bool sameName(const string& a, const string& b)
    {
        if (a.size() != b.size())
            return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (tolower(static_cast<unsigned char>(a[i])) != tolower(static_cast<unsigned char>(b[i])))
                return false;
        return true;
    }
}

// ---------------------------------------------------------------------------
// readChoice (console input helper)
// ---------------------------------------------------------------------------
int readChoice(const string& prompt, int lo, int hi)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            throw runtime_error("Input stream closed.");

        try
        {
            size_t used = 0;
            int value = stoi(line, &used);
            if (used == line.size() && value >= lo && value <= hi)
                return value;
        }
        catch (...)
        {
            // not a number, fall through and ask again
        }
        cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}

// ---------------------------------------------------------------------------
// AccountStore
// ---------------------------------------------------------------------------
AccountStore::AccountStore(const string& file) : filename(file)
{
    load();
}

// Rules for a new username: 3-16 letters, numbers or _, and not "Guest"
void AccountStore::checkName(const string& n)
{
    if (n.size() < 3 || n.size() > 16)
        throw invalid_argument("Username must be 3-16 characters.");
    for (unsigned char c : n)
        if (!isalnum(c) && c != '_')
            throw invalid_argument("Username can only use letters, numbers and _.");
    if (sameName(n, "Guest"))
        throw invalid_argument("That username is not allowed.");
}

Account* AccountStore::find(const string& n)
{
    for (auto& a : accounts)
        if (sameName(a.name, n))
            return &a;
    return nullptr;
}

// File format, one account per line:  name|password|bestXP|games
void AccountStore::load()
{
    accounts.clear();

    ifstream in(filename);
    if (!in.is_open())
        return; // no file yet, which is normal the first time

    string line;
    while (getline(in, line))
    {
        stringstream ss(line);
        string name, pw, xp, games;

        if (!getline(ss, name, '|') || !getline(ss, pw, '|') ||
            !getline(ss, xp, '|') || !getline(ss, games))
            continue; // skip bad lines

        try
        {
            Account a;
            a.name = name;
            a.password = pw;
            a.bestXP = stoi(xp);
            a.games = stoi(games);
            accounts.push_back(a);
        }
        catch (...)
        {
            continue;
        }
    }
}

void AccountStore::save() const
{
    ofstream out(filename, ios::trunc);
    if (!out.is_open())
        throw runtime_error("Could not save to " + filename);

    for (const auto& a : accounts)
        out << a.name << '|' << a.password << '|' << a.bestXP << '|' << a.games << '\n';
}

void AccountStore::registerUser(const string& name, const string& pw)
{
    checkName(name);

    if (pw.size() < 4)
        throw invalid_argument("Password must be at least 4 characters.");
    for (unsigned char c : pw)
        if (isspace(c) || c == '|')
            throw invalid_argument("Password cannot contain spaces or |.");

    if (find(name))
        throw invalid_argument("That username is already taken.");

    Account a;
    a.name = name;
    a.password = pw;
    accounts.push_back(a);
    save();
}

Account AccountStore::login(const string& name, const string& pw)
{
    Account* a = find(name);
    if (!a)
        throw runtime_error("No account with that username.");
    if (a->password != pw)
        throw runtime_error("Incorrect password.");
    return *a;
}

// Counts the game and keeps the highest XP the player has reached
void AccountStore::recordScore(const Player& p)
{
    if (p.guest)
        return;

    Account* a = find(p.name);
    if (!a)
        return;

    a->games++;
    if (p.xp > a->bestXP)
        a->bestXP = p.xp;
    save();
}

// Every player who has played, highest XP first.
// Used by show() and by the in-game leaderboard screen.
vector<Account> AccountStore::leaderboard() const
{
    vector<Account> played;
    for (const auto& a : accounts)
        if (a.games > 0)
            played.push_back(a);

    stable_sort(played.begin(), played.end(),
        [](const Account& x, const Account& y) { return x.bestXP > y.bestXP; });
    return played;
}

// Prints the leaderboard to the console
void AccountStore::show()
{
    vector<Account> played = leaderboard();

    cout << "\n=== Leaderboard ===\n";
    if (played.empty())
    {
        cout << "No games have been played yet.\n";
        return;
    }

    cout << left << setw(4) << "#" << setw(18) << "Name"
        << setw(10) << "Best XP" << "Games\n";

    int rank = 1;
    for (const auto& a : played)
        cout << left << setw(4) << rank++ << setw(18) << a.name
        << setw(10) << a.bestXP << a.games << '\n';
}