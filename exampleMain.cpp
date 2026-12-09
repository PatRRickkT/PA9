#include <SFML/Graphics.hpp>
#include <iostream>
#include "Gui.hpp"
#include "Spawn.hpp"

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "TD Test");
    RectangleShape tempBack;
    tempBack.setSize({ 1920.f,1080.f });
    tempBack.setFillColor(Color::Cyan);

    sf::Font gameFont;
    if (!gameFont.openFromFile("BBHBogle-Regular.ttf")) {
        std::cerr << "Error Loading font\n";
        return -1;
    }

    Spawn spawn(window);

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

        // Code block for menu button press
        if (gameGui.takeMenuRequest()) {
            std::cout << "Menu Button Pressed" << std::endl; // To be replaced with main menu
        }

        // Code block for dropping tower
        TowerType type;
        Vector2f pos;
        if (gameGui.takeDrop(type, pos)) { // Finds location for placing the tower
            if (spawn.placeTower(type,pos)) // Checks if valid and if so, places the tower
                gameGui.setxpCount(gameGui.getXpCount() - gameGui.getTowerCost(type)); // Deducts appropriate amount of xp
        }

        // Code block for clicking a tower upgrade
        int slot = gameGui.takeUpgradeClick();
        if (slot != -1)
            std::cout << "Upgrade Slot " << slot << std::endl;

       // Code block for making a tile turn transparent if hovering a tower over it

  
        
        window.clear(sf::Color::Black);
        spawn.drawMap();
        spawn.updateTileHighlight(window.mapPixelToCoords(sf::Mouse::getPosition(window)), gameGui.getDragState(), gameGui.getDraggedTower());
        spawn.drawTowers();
        gameGui.update(window.mapPixelToCoords(sf::Mouse::getPosition(window))); // Tracks mouse position and sends to gameGui
        gameGui.drawWorkingInterface();
        window.display();
    }
}
