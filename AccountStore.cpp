#include "Player.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

//Claude made

namespace
{
    // Usernames are not case sensitive ("Bob" and "bob" are the same account)
    bool sameName(const std::string& a, const std::string& b)
    {
        if (a.size() != b.size())
            return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
                return false;
        return true;
    }
}

// ---------------------------------------------------------------------------
// readChoice (console input helper)
// ---------------------------------------------------------------------------
int readChoice(const std::string& prompt, int lo, int hi)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
            throw std::runtime_error("Input stream closed.");

        try
        {
            std::size_t used = 0;
            int value = std::stoi(line, &used);
            if (used == line.size() && value >= lo && value <= hi)
                return value;
        }
        catch (...)
        {
            // not a number, fall through and ask again
        }
        std::cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}

// ---------------------------------------------------------------------------
// AccountStore
// ---------------------------------------------------------------------------
AccountStore::AccountStore(const std::string& file) : filename(file)
{
    load();
}

// Rules for a new username: 3-16 letters, numbers or _, and not "Guest"
void AccountStore::checkName(const std::string& n)
{
    if (n.size() < 3 || n.size() > 16)
        throw std::invalid_argument("Username must be 3-16 characters.");
    for (unsigned char c : n)
        if (!std::isalnum(c) && c != '_')
            throw std::invalid_argument("Username can only use letters, numbers and _.");
    if (sameName(n, "Guest"))
        throw std::invalid_argument("That username is not allowed.");
}

Account* AccountStore::find(const std::string& n)
{
    for (auto& a : accounts)
        if (sameName(a.name, n))
            return &a;
    return nullptr;
}

// File format, one account per line:  name|password|bestScore|bestXP|bestKills|games
void AccountStore::load()
{
    accounts.clear();

    std::ifstream in(filename);
    if (!in.is_open())
        return; // no file yet, which is normal the first time

    std::string line;
    while (std::getline(in, line))
    {
        std::stringstream ss(line);
        std::string name, pw, score, xp, kills, games;

        if (!std::getline(ss, name, '|') || !std::getline(ss, pw, '|') ||
            !std::getline(ss, score, '|') || !std::getline(ss, xp, '|') ||
            !std::getline(ss, kills, '|') || !std::getline(ss, games))
            continue; // skip bad lines

        try
        {
            Account a;
            a.name = name;
            a.password = pw;
            a.bestScore = std::stoi(score);
            a.bestXP = std::stoi(xp);
            a.bestKills = std::stoi(kills);
            a.games = std::stoi(games);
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
    std::ofstream out(filename, std::ios::trunc);
    if (!out.is_open())
        throw std::runtime_error("Could not save to " + filename);

    for (const auto& a : accounts)
        out << a.name << '|' << a.password << '|' << a.bestScore << '|'
        << a.bestXP << '|' << a.bestKills << '|' << a.games << '\n';
}

void AccountStore::registerUser(const std::string& name, const std::string& pw)
{
    checkName(name);

    if (pw.size() < 4)
        throw std::invalid_argument("Password must be at least 4 characters.");
    for (unsigned char c : pw)
        if (std::isspace(c) || c == '|')
            throw std::invalid_argument("Password cannot contain spaces or |.");

    if (find(name))
        throw std::invalid_argument("That username is already taken.");

    Account a;
    a.name = name;
    a.password = pw;
    accounts.push_back(a);
    save();
}

Account AccountStore::login(const std::string& name, const std::string& pw)
{
    Account* a = find(name);
    if (!a)
        throw std::runtime_error("No account with that username.");
    if (a->password != pw)
        throw std::runtime_error("Incorrect password.");
    return *a;
}

// Counts the game, and replaces the best result if this score beats it.
// bestXP and bestKills are the XP and kills from that best game.
void AccountStore::recordScore(const Player& p)
{
    if (p.guest)
        return;

    Account* a = find(p.name);
    if (!a)
        return;

    a->games++;
    if (p.score() > a->bestScore)
    {
        a->bestScore = p.score();
        a->bestXP = p.xp;
        a->bestKills = p.kills;
    }
    save();
}

// Leaderboard: every player who has played, highest score first
void AccountStore::show()
{
    std::vector<Account> played;
    for (const auto& a : accounts)
        if (a.games > 0)
            played.push_back(a);

    std::sort(played.begin(), played.end(),
        [](const Account& x, const Account& y) { return x.bestScore > y.bestScore; });

    std::cout << "\n=== Leaderboard ===\n";
    if (played.empty())
    {
        std::cout << "No games have been played yet.\n";
        return;
    }

    std::cout << std::left << std::setw(4) << "#" << std::setw(18) << "Name"
        << std::setw(8) << "Score" << std::setw(8) << "XP"
        << std::setw(8) << "Kills" << "Games\n";

    int rank = 1;
    for (const auto& a : played)
        std::cout << std::left << std::setw(4) << rank++ << std::setw(18) << a.name
        << std::setw(8) << a.bestScore << std::setw(8) << a.bestXP
        << std::setw(8) << a.bestKills << a.games << '\n';
}