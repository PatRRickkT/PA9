

// Reads one integer from the player. Throws if the input is not a number
// so the caller can catch it and ask again.
static int readInt(const string& prompt)
{
    cout << prompt;
    int value;
    if (!(cin >> value))
    {
        if (cin.eof())
        {
            throw runtime_error("Input stream closed");
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Please enter a number.");
    }
    return value;
}

// Keeps asking until the player enters a number between lo and hi.
static int readChoice(const string& prompt, int lo, int hi)
{
    while (true)
    {
        try
        {
            int v = readInt(prompt);
            if (v < lo || v > hi)
            {
                throw out_of_range("Choose a number from " + to_string(lo) + " to " + to_string(hi) + ".");
            }
            return v;
        }
        catch (const invalid_argument& e)
        {
            cout << "  ! " << e.what() << "\n";
        }
        catch (const out_of_range& e)
        {
            cout << "  ! " << e.what() << "\n";
        }
    }
}

// The player for the current game. Created at sign in, filled in by the game code.
struct Player
{
    string name = "Guest";   // username, or "Guest" if they did not sign in
    bool guest = true;       // guests can play but their score is not saved
    int xp = 0;              // updated by the game code when enemies die / XP is spent
    int kills = 0;           // updated by the game code when enemies die
    bool gameOver = false;   // set to true by the game code when the base is destroyed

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
    string name;
    string password;
    int bestScore = 0;
    int bestXP = 0;
    int bestKills = 0;
    int games = 0;
};

// Reads and writes players.txt. Handles creating accounts, sign in, saving the
// best infinite mode score per player, and showing the leaderboard.
class AccountStore
{
    string filename;
    vector<Account> accounts;

    // Rules for a new username.
    static void checkName(const string& n)
    {
        if (n.size() < 3 || n.size() > 16)
        {
            throw invalid_argument("Username must be 3-16 characters.");
        }
        for (char c : n)
        {
            if (!isalnum(static_cast<unsigned char>(c)) && c != '_')
            {
                throw invalid_argument("Username may only use letters, numbers and _.");
            }
        }
    }

    // Returns the account with this username, or nullptr if there is none.
    Account* find(const string& n)
    {
        for (auto& a : accounts)
        {
            if (a.name == n)
            {
                return &a;
            }
        }
        return nullptr;
    }

    // Reads the whole file into memory. If the file does not exist yet (first run) it starts empty.
    void load()
    {
        accounts.clear();
        ifstream in(filename);
        if (!in)
        {
            return;
        }
        string line;
        int lineNo = 0;
        while (getline(in, line))
        {
            ++lineNo;
            if (line.empty())
            {
                continue;
            }
            try
            {
                vector<string> f;
                string part;
                istringstream ss(line);
                while (getline(ss, part, '|'))
                {
                    f.push_back(part);
                }
                if (f.size() != 6)
                {
                    throw runtime_error("wrong field count");
                }
                Account a;
                a.name = f[0];
                a.password = f[1];
                a.bestScore = stoi(f[2]);
                a.bestXP = stoi(f[3]);
                a.bestKills = stoi(f[4]);
                a.games = stoi(f[5]);
                accounts.push_back(a);
            }
            catch (const exception&)
            {
                cerr << "Warning: skipped bad line " << lineNo << " in " << filename << "\n";
            }
        }
    }

    // Writes every account back to the file. Writes to a temp file first,
    // then swaps it in, so a crash cannot leave a half-written players.txt.
    void save() const
    {
        string tmp = filename + ".tmp";
        {
            ofstream out(tmp, ios::trunc);
            if (!out)
            {
                throw runtime_error("Cannot write " + tmp);
            }
            for (const auto& a : accounts)
            {
                out << a.name << '|' << a.password << '|' << a.bestScore << '|' << a.bestXP << '|'
                    << a.bestKills << '|' << a.games << '\n';
            }
            if (!out)
            {
                throw runtime_error("Error while writing " + tmp);
            }
        }
        filesystem::rename(tmp, filename);
    }

public:
    explicit AccountStore(const string& file) : filename(file)
    {
    }
    void registerUser(const string& name, const string& pw)
    {
        checkName(name);
        if (pw.size() < 4)
        {
            throw invalid_argument("Password must be at least 4 characters.");
        }
        if (pw.find('|') != string::npos)
        {
            throw invalid_argument("Password cannot contain |.");
        }
        load();
        if (find(name))
        {
            throw invalid_argument("That username is taken.");
        }
        Account a;
        a.name = name;
        a.password = pw;
        accounts.push_back(a);
        save();
    }

    // Checks the username and password. Returns the saved account or throws.
    Account login(const string& name, const string& pw)
    {
        load();
        Account* a = find(name);
        if (!a || a->password != pw)
        {
            throw runtime_error("Wrong username or password.");
        }
        return *a;
    }

    // Saves the player's result after an infinite mode game.
    // Only their best run is kept. Guests are not saved.
    void recordScore(const Player& p)
    {
        if (p.guest)
        {
            return;
        }
        load();
        Account* a = find(p.name);
        if (!a)
        {
            throw runtime_error("Account no longer exists in " + filename);
        }
        ++a->games;
        if (p.score() > a->bestScore)
        {
            a->bestScore = p.score();
            a->bestXP = p.xp;
            a->bestKills = p.kills;
        }
        save();
    }

    // Prints every player who has played, highest score first.
    void show()
    {
        load();
        vector<Account> sorted = accounts;
        sort(sorted.begin(), sorted.end(),
            [](const Account& a, const Account& b)
            {
                return a.bestScore > b.bestScore;
            });
        cout << "\n===== LEADERBOARD (Infinite Mode) =====\n";
        int rank = 0;
        for (const auto& a : sorted)
        {
            if (a.games == 0)
            {
                continue;
            }
            cout << ++rank << ". " << a.name << "  Score " << a.bestScore << "  XP " << a.bestXP
                << "  Kills " << a.bestKills << "\n";
        }
        if (rank == 0)
        {
            cout << "No scores yet.\n";
        }
    }
};
