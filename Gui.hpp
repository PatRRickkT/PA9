#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include "TowerType.hpp"

using sf::Font;
using sf::RenderWindow;
using sf::Text;
using sf::RectangleShape;
using sf::Sprite;
using sf::Texture;
using sf::Color;
using sf::FloatRect;
using sf::Vector2f;
using std::string;
using std::to_string;

// Used ai to learn how to handle events.
// Prompt: if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()). Can you explain what
// each part of this means
// Reason: I wanted to understand how the events worked and what each part does.
// Response: sf::Event can be a variety of types such as key pressed, key released, etc.
// getIf<T> Checks if the event is currently that event. In this case, checks if event is key pressed
// sf::Event::KeyPressed is the actual event, one of many you can choose from.
// and finally wrapping it in an "if" statement is the trick. Declaring the variable inside of an
// if statement uses it as the condition. If that event is happening, then it will run the code
// inside of the if statement body.
class Gui
{
private:
	//----------------------------- Data members
	// Program constants
	Font& font;
	RenderWindow& window;
	Vector2f mousePos;
	
	// Other program values
	bool menuRequested; // Checks if user clicked on menu (bool value to be used outside of gui to display menu)

	// Stat values
	int xpCount;
	int baseHealth;
	int waveNumber;
	
	// Gui textures
	Texture heartTexture;
	Texture menuTexture;
	Texture gunTexture;
	// CUT (flamethrower): Texture flameTexture;
	Texture wallTexture;

	// Gui Base Layout
	Sprite heartSprite;
	Text xpCountText;
	Text baseHealthText;
	Text waveNumberText;
	RectangleShape menuButton;

	// Interface Background
	RectangleShape interfaceBack;

	// Tower interface 
	RectangleShape towerInterfaceBase;
	RectangleShape towerTitleBase;
	Text towerTitle;
	
	// CUT (upgrades): // Upgrade interface
	// CUT (upgrades): RectangleShape upgradeInterfaceBase;
	// CUT (upgrades): RectangleShape upgradeTitleBase;
	// CUT (upgrades): Text upgradeTitle;


	// CUT (upgrades): // Upgrade slots
	// CUT (upgrades): bool upgradesVisible;
	// CUT (upgrades): TowerType selectedTower;
	// CUT (upgrades): RectangleShape upgradeSlots[3];
	// CUT (upgrades): std::vector<Text> upgradeLabels;
	// CUT (upgrades): int upgradeClicked; // -1 = none, otherwise slot index 0-2

	// Tower buttons
	RectangleShape gunTowerLogo;
	// CUT (flamethrower): RectangleShape flamethrowerTowerLogo;
	RectangleShape wallTowerLogo;

	// Tower prices
	Text gunCostText;
	// CUT (flamethrower): Text flameCostText;
	Text wallCostText;

	// Dragging & dropping towers
	bool dragging; // Checks if dragging after clicking
	TowerType draggedTower;
	RectangleShape dragGhost; // Transparent copy of the icon that follows the cursor when dragging

	bool dropReady; // Checks if drop placement is valid
	TowerType droppedTower; // Which tower is being placed
	Vector2f dropPosition; // Where tower is being placed

	// Game over screen
	RectangleShape gameOverOverlay;
	Text gameOverText;
	Text winText; // Shown after the last wave is cleared

	// Restart button (only on the win / game over screens)
	RectangleShape restartButton;
	Text restartText;
	bool restartVisible = false;   // True while the win or game over screen is up
	bool restartRequested = false; // Set when the restart button is clicked

	//----------------------------- Helper Functions
	bool loadTexture(Texture& texture, const string& filePath); // Loads textures from file

	void centerWaveText(); // Centers the wave text in the middle of the screen

	void updateHover(RectangleShape& button); // Updates transparency when hovering over a button

	void startDrag(TowerType type); // Initiates icon dragging

	void updateTowerButton(RectangleShape& button, TowerType type); // Makes tower icon grayed out if player can't afford

public:
	// Standard Functions

	Gui(Font& gameFont, RenderWindow& gameWindow); // Parameterized constructor for getting font and getting renderwindow from main
												   // and draws the layout.

	~Gui() {
	}

	// getters
	int getXpCount() const{
		return xpCount;
	}
	int getBaseHealth() const{
		return baseHealth;
	}
	int getWaveNum() const {
		return waveNumber;
	}
	TowerType getDraggedTower() const{
		return draggedTower;
	}
	bool getDragState() const {
		return dragging;
	}


	// setters (also updates text on screen)
	void setxpCount(int newCount) {
		xpCount = newCount;
		xpCountText.setString("XP: " + to_string(xpCount));
	}
	void setBaseHealth(int newHealth){
		baseHealth = newHealth;
		baseHealthText.setString(to_string(baseHealth));
	}
	void setWaveNum(int newWave) {
		waveNumber = newWave;
		waveNumberText.setString("Wave " + to_string(waveNumber));
		centerWaveText();
	}
	void setWaveCountdown(int nextWave, int secondsLeft) { // Shown in the wave text during the break between waves
		waveNumberText.setString("Wave " + to_string(nextWave) + " in " + to_string(secondsLeft));
		centerWaveText();
	}

	

	//---------------------------------------------------------
	// Displaying interface

	void drawWorkingInterface(); // Wraps all gui functions and layout to display and interact with main

	void drawGuiLayout(); // Draws the layout/look of gui with working menu button
						  // (to be used in drawWorkingInterface in conjuction with other draw/interaction functions)
	
	void drawTowerLogos(); // Displays tower logos in tower interface

	// CUT (upgrades): void showUpgrades(TowerType type); // Opens the upgrade panel for chosen tower
	// CUT (upgrades): void hideUpgrades();               // Closes upgrade panel for chosen tower
	// CUT (upgrades): void drawUpgradePanel();           // Draws the slots if visible

	void drawGameOver(); // Dims the screen and shows "GAME OVER"
	void drawWin();      // Dims the screen and shows "YOU WIN"
	//---------------------------------------------------------
	// Screen interaction


	void update(Vector2f newMousePos); // Wraps all mouse hovering interactions

	bool isHovering(const RectangleShape& button)const ; // Checks if cursor is over a button

	void handleEvent(const sf::Event& event); // Handles all events (screen clicks, dragging, etc.)

	void setRestartVisible(bool visible) { restartVisible = visible; } // Call with true while the win/game over screen is shown
	bool takeRestartRequest(); // Returns true once after the restart button is clicked
	bool takeMenuRequest(); // Resets menu request back to false so program only reads one menu click each time
							// Takes the bool value to be used with opening up the main menu
	bool takeDrop(TowerType& type, Vector2f& position); // Resets drop indicator back to false after tower placement 
														// Output parameters for which tower is going to be dropped and where.
	int getTowerCost(TowerType type) const; // Returns the cost of a chosen tower

	bool canAfford(TowerType type) const; // Checks if there is enough XP for player to purchase tower

	// CUT (upgrades): int takeUpgradeClick(); // Returns which upgrade slot was clicked and resets back to -1
	//---------------------------------------------------------
	// Other
	void reset(); // Function for resseting values if we include a new game implementation after one has been done


};

