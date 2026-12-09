#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory> //for unique_ptr enemy
#include "Gui.hpp"
#include "Spawn.hpp"
#include "Entity.h"
#include "Zombie1.h"

int main()
{
    srand(static_cast<unsigned>(time(0)));
	sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "TD Test");
    RectangleShape tempBack;
    tempBack.setSize({ 1920.f,1080.f });
    tempBack.setFillColor(Color::Cyan);
    window.setFramerateLimit(60);
    int Zombie1Counter = 0;
    int waveCounter = 1;
    float elapsedTime = 0.f;
    float randomSpawnTime = 0.f;
    bool gameOver = false;

    sf::Font gameFont;
    if (!gameFont.openFromFile("BBHBogle-Regular.ttf")) {
        std::cerr << "Error Loading font\n";
        return -1;
    }

    Spawn spawn(window);
    vector<Vector2i> waypoints = spawn.buildSpawnPoint();

    vector<Vector2f> path;
    for (const Vector2i& w : waypoints)
        path.push_back({ (w.x + 0.5f) * Spawn::TILE_SIZE, (w.y + 0.5f) * Spawn::TILE_SIZE });

    vector<std::unique_ptr<Entity>> enemies; //vector holding enemies
    sf::Clock clock;
    float timerSpawn = 0.f;

    Gui gameGui(gameFont, window);
    gameGui.setxpCount(500);
    gameGui.showUpgrades(TowerType::Flamethrower);

    // All this code is just example implementation depending on where we decide to store main
    // Game loop. Contains pseudocode for where other implementation details will be.
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            gameGui.handleEvent(*event);
        }

        if (!gameOver) {
            // Code block for menu button press
            if (gameGui.takeMenuRequest()) {
                std::cout << "Menu Button Pressed" << std::endl; // To be replaced with main menu
            }

            // Code block for dropping tower
            TowerType type;
            Vector2f pos;
            if (gameGui.takeDrop(type, pos)) { // Finds location for placing the tower
                if (spawn.placeTower(type, pos)) // Checks if valid and if so, places the tower
                    gameGui.setxpCount(gameGui.getXpCount() - gameGui.getTowerCost(type)); // Deducts appropriate amount of xp
            }

            // Code block for clicking a tower upgrade
            int slot = gameGui.takeUpgradeClick();
            if (slot != -1)
                std::cout << "Upgrade Slot " << slot << std::endl;

            float dt = clock.restart().asSeconds();
            spawn.updateTowers(dt, enemies);

            timerSpawn += dt;
            elapsedTime += dt;
            randomSpawnTime = 1 + (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)) * 100.f;

            if (timerSpawn >= randomSpawnTime) {
                timerSpawn = 0.f;
                auto enemy = std::make_unique<Zombie1>(6);
                ++Zombie1Counter;//counter counts how many zoms


                if (Zombie1Counter > 10 && waveCounter == 1) { // if in 1st, 2nd, or 3rd wave - limit amount of zombies
                    continue;
                }
                else if (Zombie1Counter > 5 && waveCounter == 2) {
                    continue;
                }
                else if (Zombie1Counter > 10 && waveCounter == 3) {
                    continue;
                }
                enemy->setWaypoints(path);
                enemies.push_back(std::move(enemy));
            }

            for (auto it = enemies.begin(); it != enemies.end(); ) {
                (*it)->update(dt); // move enemy for frame


                if (!(*it)->isAlive()) {

                    gameGui.setxpCount(gameGui.getXpCount() + (*it)->xpValue()); // if not alive-> set XP in gui bar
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
        window.display();
    }

    std::cout << "Zombies: " << Zombie1Counter << std::endl;
    if (gameOver)
        std::cout << "Game over, base died" << std::endl;
    return 0;
}
