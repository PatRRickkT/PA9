#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib> 
#include <exception> 
#include <memory> //for unique_ptr enemy
#include "Gui.hpp"
#include "Spawn.hpp"
#include "Entity.h"
#include "Zombie1.h"
#include "run.hpp" 
#include "gameLoop.h"

GameResult runGame(RenderWindow& window, Font& gameFont, AccountStore& store, Player& player, GameMode mode)
{

    RectangleShape tempBack;
    tempBack.setSize({ 1920.f,1080.f });
    tempBack.setFillColor(Color::Cyan);
    window.setFramerateLimit(60);
    int Zombie1Counter = 0; // Total zombies spawned this game
    int waveCounter = 1;
    float elapsedTime = 0.f;
    bool gameOver = false;
    bool gameWon = false;

    // Waves. Change these numbers to tune difficulty.
    struct WaveInfo {
        int zombieCount;  // How many zombies spawn this wave
        int zombieHealth; // Health of each zombie
    };
    const WaveInfo waves[] = {
        { 10, 6 },  // Wave 1
        { 15, 8 },  // Wave 2
        { 20, 10 }  // Wave 3
    };
    const int TOTAL_WAVES = sizeof(waves) / sizeof(waves[0]);
    const float WAVE_BREAK = 5.f; // Seconds between waves to place towers

    auto getWave = [&](int number) -> WaveInfo
        {
            if (number <= TOTAL_WAVES)
                return waves[number - 1];
            int extra = number - TOTAL_WAVES;
            return { waves[TOTAL_WAVES - 1].zombieCount + 5 * extra, waves[TOTAL_WAVES - 1].zombieHealth + 2 * extra };
        };

    int spawnedThisWave = 0;  // Zombies spawned so far in the current wave
    float nextSpawnTime = 1.f; // Seconds until the next zombie spawns
    bool betweenWaves = false; // True during the break after a wave is cleared
    float breakTimer = 0.f;

    Spawn spawn(window);
    vector<Vector2i> waypoints = spawn.buildSpawnPoint();

    vector<Vector2f> path;
    for (const Vector2i& w : waypoints)
        path.push_back({ (w.x + 0.5f) * Spawn::TILE_SIZE, (w.y + 0.5f) * Spawn::TILE_SIZE });

    vector<std::unique_ptr<Entity>> enemies; //vector holding enemies
    sf::Clock clock;
    float timerSpawn = 0.f;

    Gui gameGui(gameFont, window);
    const int STARTING_XP = 500;
    gameGui.setxpCount(STARTING_XP);
    // CUT (upgrades): gameGui.showUpgrades(TowerType::Flamethrower);

    player.xp = 0;
    player.kills = 0;
    player.gameOver = false;
    bool scoreSaved = false;

    auto saveScore = [&]()
        {
            if (scoreSaved || mode != GameMode::Infinite) // Only Infinite Mode scores go on the leaderboard
                return;
            scoreSaved = true;
            try
            {
                store.recordScore(player); // guests are ignored by recordScore
            }
            catch (const std::exception& e)
            {
                std::cerr << "Could not save score: " << e.what() << "\n"; // a file error shouldn't crash the game
            }
        };

    while (window.pollEvent()) {} 

    while (window.isOpen()) 
    {
        gameGui.setRestartVisible(gameOver || gameWon); 

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            gameGui.handleEvent(*event);
        }

        // Restart button clicked: put everything back to how a new game starts
        if (gameGui.takeRestartRequest()) {
            enemies.clear();
            spawn.clearTowers();
            gameGui.reset(); // XP 0, base health 3, wave 1, closes panels
            gameGui.setxpCount(STARTING_XP);

            gameOver = false;
            gameWon = false;
            waveCounter = 1;
            spawnedThisWave = 0;
            Zombie1Counter = 0;
            timerSpawn = 0.f;
            nextSpawnTime = 1.f;
            betweenWaves = false;
            breakTimer = 0.f;
            elapsedTime = 0.f;
            player.xp = 0; // Added: a restart is a new run for the leaderboard
            player.kills = 0;
            player.gameOver = false;
            scoreSaved = false;
            clock.restart(); // So the first frame doesn't count the time spent on the end screen
        }

        // Code block for menu button press
        if (gameGui.takeMenuRequest()) { 
            saveScore(); 
            return GameResult::BackToMenu; 
        }

        if (!gameOver && !gameWon) {
            // Code block for dropping tower
            TowerType type;
            Vector2f pos;
            if (gameGui.takeDrop(type, pos)) { // Finds location for placing the tower
                if (spawn.placeTower(type, pos)) // Checks if valid and if so, places the tower
                    gameGui.setxpCount(gameGui.getXpCount() - gameGui.getTowerCost(type)); // Deducts appropriate amount of xp
            }

            // CUT (upgrades): // Code block for clicking a tower upgrade
            // CUT (upgrades): int slot = gameGui.takeUpgradeClick();
            // CUT (upgrades): if (slot != -1)
            // CUT (upgrades):     std::cout << "Upgrade Slot " << slot << std::endl;

            float dt = clock.restart().asSeconds();
            spawn.updateTowers(dt, enemies);

            elapsedTime += dt;
            const WaveInfo wave = getWave(waveCounter); 

            if (betweenWaves) {
                // Break between waves: count down, then start the next wave
                breakTimer -= dt;
                if (breakTimer <= 0.f) {
                    betweenWaves = false;
                    ++waveCounter;
                    spawnedThisWave = 0;
                    timerSpawn = 0.f;
                    nextSpawnTime = 1.f;
                    gameGui.setWaveNum(waveCounter);
                }
                else {
                    gameGui.setWaveCountdown(waveCounter + 1, static_cast<int>(breakTimer) + 1);
                }
            }
            else if (spawnedThisWave < wave.zombieCount) {
                // Spawn this wave's zombies one at a time, 1 to 3 seconds apart
                timerSpawn += dt;
                if (timerSpawn >= nextSpawnTime) {
                    timerSpawn = 0.f;
                    nextSpawnTime = 1.f + (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)) * 2.f;

                    auto enemy = std::make_unique<Zombie1>(wave.zombieHealth);
                    enemy->setWaypoints(path);
                    enemies.push_back(std::move(enemy));
                    ++spawnedThisWave;
                    ++Zombie1Counter;
                }
            }

            char game = '\0';
            if (mode == GameMode::Infinite) { // for damage done Infinite or Normal mode
                game = 'I'; 
            }
            else {
                game = 'N';
            }
            for (auto it = enemies.begin(); it != enemies.end();) {
                Entity& e1 = *(*it);

                int Col = 0;
                int Row = 0;
                bool blocked = false;
                if (e1.hasNextWaypoint()) { // if enemy has next waypoint

                    Vector2f next = e1.nextWaypoint();
                    Col = static_cast<int>(next.x / Spawn::TILE_SIZE); 
                    Row = static_cast<int>(next.y / Spawn::TILE_SIZE);
                    blocked = (spawn.getTile(Row, Col) == TileType::Wall); // blocked?
                }

                e1.setBlocked(blocked);//set blocked status

                e1.update(dt);// move enemy for frame

                if (blocked && e1.getAttackReady()) { // if blocked = true and attack is ready
                    spawn.damageWall(Row, Col, e1.damageDone(game, waveCounter));//damage wall, damage multiplier applied
                }
                if (!(*it)->isAlive()) {

                    gameGui.setxpCount(gameGui.getXpCount() + (*it)->xpValue()); // if not alive-> set XP in gui bar
                    player.xp += (*it)->xpValue(); // Added: total XP earned this run, spending XP on towers doesn't lower it
                    ++player.kills; // Added
                    it = enemies.erase(it); // if not alive -> remove

                }
                else if ((*it)->hasBreachedBase()) {
                    it = enemies.erase(it);
                    gameGui.setBaseHealth(gameGui.getBaseHealth() - 1);
                    if (gameOver = (gameGui.getBaseHealth() <= 0)) {
                        break;

                    }
                }
                else {
                    ++it;
                }
            }

            // Wave cleared: every zombie spawned and none left on the map
            if (!gameOver && !betweenWaves && spawnedThisWave >= wave.zombieCount && enemies.empty()) {
                if (mode != GameMode::Infinite && waveCounter >= TOTAL_WAVES) { 
                    gameWon = true;
                }
                else {
                    betweenWaves = true;
                    breakTimer = WAVE_BREAK;
                }
            }

            if (gameOver || gameWon) {
                player.gameOver = gameOver;
                saveScore();
            }
        }

        window.clear(sf::Color::Black);
        spawn.drawMap();
        spawn.updateTileHighlight(window.mapPixelToCoords(sf::Mouse::getPosition(window)), gameGui.getDragState(), gameGui.getDraggedTower());
        spawn.drawTowers();
        for (const auto& e : enemies) e->draw(window);
        spawn.updateTileHighlight(window.mapPixelToCoords(sf::Mouse::getPosition(window)),
            gameGui.getDragState(), gameGui.getDraggedTower());
        gameGui.update(window.mapPixelToCoords(sf::Mouse::getPosition(window))); // Tracks mouse position and sends to gameGui
        gameGui.drawWorkingInterface();
        if (gameOver)
            gameGui.drawGameOver();
        else if (gameWon)
            gameGui.drawWin();
        window.display();
    } 

    saveScore(); 

    std::cout << "Zombies: " << Zombie1Counter << std::endl;
    if (gameOver)
        std::cout << "Game over, base died" << std::endl;
    else if (gameWon)
        std::cout << "You win! Survived all " << TOTAL_WAVES << " waves" << std::endl;

    return GameResult::Quit;
}