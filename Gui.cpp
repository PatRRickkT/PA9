#include "Gui.hpp"


bool Gui::loadTexture(Texture& texture, const string& filePath)
{
	if (!texture.loadFromFile(filePath)) {
		std::cerr << "Couldn't open" << filePath << std::endl;
		return false;
	}
	return true;
}

void Gui::centerWaveText()
{
	FloatRect bounds = waveNumberText.getLocalBounds();
	waveNumberText.setOrigin(bounds.position + bounds.size / 2.f);
	waveNumberText.setPosition({ 1920.f / 2.f, 50.f });
}

void Gui::updateHover(RectangleShape& button)
{
	if (isHovering(button))
		button.setFillColor(Color(255, 255, 255, 128));
	else
		button.setFillColor(Color(255, 255, 255, 255));
}

void Gui::startDrag(TowerType type)
{
	dragging = true;
	draggedTower = type;

	// Depending on type, makes drag ghost the appropriate texture for chosen tower
	switch (type) {
	case TowerType::Gun: dragGhost.setTexture(&gunTexture, true); break;
	// CUT (flamethrower): case TowerType::Flamethrower: dragGhost.setTexture(&flameTexture, true); break;
	case TowerType::Wall: dragGhost.setTexture(&wallTexture, true);  break;
	default: break;
	}

	dragGhost.setPosition(mousePos);
}

void Gui::updateTowerButton(RectangleShape& button, TowerType type)
{
	if (!canAfford(type))
		button.setFillColor(Color(90, 90, 90, 255)); // Grays out icon
	else
		updateHover(button); // If can afford, supports all tower placement operations
}

Gui::Gui(Font& gameFont, RenderWindow& gameWindow) :
	font(gameFont),
	window(gameWindow),
	xpCount(0),
	baseHealth(3),
	waveNumber(1),
	mousePos{},
	menuRequested(false),
	heartSprite(heartTexture),
	xpCountText(gameFont, "XP: 0", 50),
	baseHealthText(gameFont, "3", 50),
	waveNumberText(gameFont, "Wave 1", 80),
	towerTitle(gameFont, "Towers", 50),
	// CUT (upgrades): upgradeTitle(gameFont, "Upgrades", 50),
	// CUT (upgrades): upgradesVisible(false),
	// CUT (upgrades): selectedTower(TowerType::None),
	// CUT (upgrades): upgradeClicked(-1),
	gunCostText(gameFont, to_string(getTowerCost(TowerType::Gun)), 30),
	// CUT (flamethrower): flameCostText(gameFont, to_string(getTowerCost(TowerType::Flamethrower)), 30),
	wallCostText(gameFont, to_string(getTowerCost(TowerType::Wall)), 30),
	dragging(false),
	draggedTower(TowerType::None),
	dropReady(false),
	droppedTower(TowerType::None),
	dropPosition{},
	gameOverText(gameFont, "GAME OVER", 150),
	winText(gameFont, "YOU WIN", 150),
	restartText(gameFont, "RESTART", 60)
{ 
	// Texture loading
	loadTexture(heartTexture, "HeartImage.png");
	loadTexture(menuTexture, "MenuSymbol.png");
	loadTexture(gunTexture, "GunImage.png");
	// CUT (flamethrower): loadTexture(flameTexture, "FlameImage.png");
	loadTexture(wallTexture, "WallImage.png");

	// Stat texts & menu
	heartSprite.setTexture(heartTexture, true); 
	heartSprite.setScale({ .3f, .3f });
	heartSprite.setPosition({ 25.f, 25.f });

	baseHealthText.setPosition({ 125.f, 35.f });

	xpCountText.setPosition({ 28.f, 100.f });

	centerWaveText();

	menuButton.setSize({ 75.f, 75.f });
	menuButton.setPosition({ 1820.f, 25.f });
	menuButton.setTexture(&menuTexture, false);

	// Interface Background
	interfaceBack.setSize({ 1920.f,220.f });
	interfaceBack.setPosition({ 0.f,781.f });
	interfaceBack.setFillColor(Color::Yellow);
	interfaceBack.setOutlineThickness(1);
	interfaceBack.setOutlineColor(Color::Black);

	// ---------------------------------------------------------
	// Tower interface shapes & text
	towerInterfaceBase.setSize({ 1920.f, 200.f}); // Full width while the upgrade panel is cut (was 720 wide)
	towerInterfaceBase.setPosition({ 0.f, 880.f });
	towerInterfaceBase.setFillColor(Color::Yellow);
	towerInterfaceBase.setOutlineThickness(1);
	towerInterfaceBase.setOutlineColor(Color::Black);

	towerTitleBase.setSize({ 210.f, 60.f });
	towerTitleBase.setPosition({ 0.f, 819.f });
	towerTitleBase.setFillColor(Color::Yellow);
	towerTitleBase.setOutlineThickness(1);
	towerTitleBase.setOutlineColor(Color::Black);

	towerTitle.setPosition({ 32.f, 819.f });
	towerTitle.setFillColor(Color::Black);

	// ---------------------------------------------------------
	// CUT (upgrades): // Upgrade interface shapes & text
	// CUT (upgrades): upgradeInterfaceBase.setSize({ 1198.f, 200.f});
	// CUT (upgrades): upgradeInterfaceBase.setPosition({ 722.f, 880.f });
	// CUT (upgrades): upgradeInterfaceBase.setFillColor(Color::Yellow);
	// CUT (upgrades): upgradeInterfaceBase.setOutlineThickness(1);
	// CUT (upgrades): upgradeInterfaceBase.setOutlineColor(Color::Black);

	// CUT (upgrades): upgradeTitleBase.setSize({ 250.f, 60.f });
	// CUT (upgrades): upgradeTitleBase.setPosition({ 1670.f, 819.f });
	// CUT (upgrades): upgradeTitleBase.setFillColor(Color::Yellow);
	// CUT (upgrades): upgradeTitleBase.setOutlineThickness(1);
	// CUT (upgrades): upgradeTitleBase.setOutlineColor(Color::Black);

	// CUT (upgrades): upgradeTitle.setPosition({ 1700.f, 819.f });
	// CUT (upgrades): upgradeTitle.setFillColor(Color::Black);
	
	// CUT (upgrades): // Upgrade slots display when clicking on a tower
	// CUT (upgrades): for (int i = 0; i < 3; i++) // Loops through each of the 3 slots for all the upgrades. (Actual upgrades changed in showUpgrades())
	// CUT (upgrades): {
		// CUT (upgrades): upgradeSlots[i].setSize({ 150.f, 150.f });
		// CUT (upgrades): upgradeSlots[i].setPosition({ 780.f + i * 460.f, 905.f });
		// CUT (upgrades): upgradeSlots[i].setFillColor(Color::White);
		// CUT (upgrades): upgradeSlots[i].setOutlineColor(Color::Black);
		// CUT (upgrades): upgradeSlots[i].setOutlineThickness(1);

		// CUT (upgrades): upgradeLabels.emplace_back(gameFont, "", 24);  
		// CUT (upgrades): upgradeLabels[i].setFillColor(Color::Black);
		// CUT (upgrades): upgradeLabels[i].setPosition({ 788.f + i * 460.f, 965.f });
	// CUT (upgrades): }

	// ---------------------------------------------------------
	// Tower logos
	gunTowerLogo.setSize({ 150.f, 150.f });
	gunTowerLogo.setPosition({ 60.f, 910.f });
	gunTowerLogo.setTexture(&gunTexture, false);
	gunCostText.setPosition({ 65.f, 1020.f });
	gunCostText.setFillColor(Color::White);
	gunCostText.setOutlineColor(Color::Black);
	gunCostText.setOutlineThickness(2.f);

	// CUT (flamethrower): flamethrowerTowerLogo.setSize({ 150.f, 150.f });
	// CUT (flamethrower): flamethrowerTowerLogo.setPosition({ 280.f, 910.f });
	// CUT (flamethrower): flamethrowerTowerLogo.setTexture(&flameTexture, false);
	// CUT (flamethrower): flameCostText.setPosition({ 285.f, 1020.f });
	// CUT (flamethrower): flameCostText.setFillColor(Color::White);
	// CUT (flamethrower): flameCostText.setOutlineColor(Color::Black);
	// CUT (flamethrower): flameCostText.setOutlineThickness(2.f);

	wallTowerLogo.setSize({ 150.f, 150.f });
	wallTowerLogo.setPosition({ 280.f, 910.f }); // Flamethrower's spot while it's cut (was x = 500)
	wallTowerLogo.setTexture(&wallTexture, false);
	wallCostText.setPosition({ 285.f, 1020.f }); // (was x = 505)
	wallCostText.setFillColor(Color::White);
	wallCostText.setOutlineColor(Color::Black);
	wallCostText.setOutlineThickness(2.f);

	// Dragging
	dragGhost.setSize({ 150.f, 150.f });
	dragGhost.setOrigin({ 75.f, 75.f });
	dragGhost.setFillColor(Color(255, 255, 255, 160));

	// Game Over layout
	gameOverOverlay.setSize({ 1920.f, 1080.f });
	gameOverOverlay.setFillColor(Color(0, 0, 0, 170));

	FloatRect goBounds = gameOverText.getLocalBounds();
	gameOverText.setOrigin(goBounds.position + goBounds.size / 2.f);
	gameOverText.setPosition({ 960.f, 450.f });
	gameOverText.setFillColor(Color::Red);

	// Win layout (uses the same dark overlay)
	FloatRect winBounds = winText.getLocalBounds();
	winText.setOrigin(winBounds.position + winBounds.size / 2.f);
	winText.setPosition({ 960.f, 450.f });
	winText.setFillColor(Color::Green);

	// Restart button, centered under the win / game over text
	restartButton.setSize({ 400.f, 110.f });
	restartButton.setOrigin({ 200.f, 55.f });
	restartButton.setPosition({ 960.f, 620.f });
	restartButton.setFillColor(Color::Yellow);
	restartButton.setOutlineThickness(4.f);
	restartButton.setOutlineColor(Color::Black);

	FloatRect rBounds = restartText.getLocalBounds();
	restartText.setOrigin(rBounds.position + rBounds.size / 2.f);
	restartText.setPosition({ 960.f, 620.f });
	restartText.setFillColor(Color::Black);
}

void Gui::drawWorkingInterface()
{
	drawGuiLayout();
	drawTowerLogos();
	// CUT (upgrades): drawUpgradePanel();
	if (dragging) // if dragging tower, draws the icon
		window.draw(dragGhost);
}

void Gui::drawGuiLayout()
{
	window.draw(heartSprite);
	window.draw(baseHealthText);
	window.draw(xpCountText);
	window.draw(waveNumberText);
	window.draw(menuButton);

	window.draw(interfaceBack);
	window.draw(towerInterfaceBase);
	// CUT (upgrades): window.draw(upgradeInterfaceBase);
	window.draw(towerTitleBase);
	// CUT (upgrades): window.draw(upgradeTitleBase);

	window.draw(towerTitle);
	// CUT (upgrades): window.draw(upgradeTitle);
}

void Gui::drawTowerLogos()
{
	window.draw(gunTowerLogo);
	// CUT (flamethrower): window.draw(flamethrowerTowerLogo);
	window.draw(wallTowerLogo);
	window.draw(gunCostText);
	// CUT (flamethrower): window.draw(flameCostText);
	window.draw(wallCostText);
}

// CUT (upgrades): void Gui::showUpgrades(TowerType type)
// CUT (upgrades): {
	// CUT (upgrades): const char* names[3] = { "", "", "" };

	// CUT (upgrades): switch (type)
	// CUT (upgrades): {
	// CUT (upgrades): case TowerType::Gun:
		// CUT (upgrades): names[0] = "Damage"; names[1] = "Fire Rate"; names[2] = "Range";
		// CUT (upgrades): break;
	// CUT (upgrades): case TowerType::Flamethrower:
		// CUT (upgrades): names[0] = "Damage"; names[1] = "Spray Angle"; names[2] = "Burn";
		// CUT (upgrades): break;
	// CUT (upgrades): case TowerType::Wall:
		// CUT (upgrades): names[0] = "Health"; names[1] = "Mine"; names[2] = "Electricity";
		// CUT (upgrades): break;
	// CUT (upgrades): default:
		// CUT (upgrades): hideUpgrades();
		// CUT (upgrades): return;
	// CUT (upgrades): }

	// CUT (upgrades): for (int i = 0; i < 3; i++)
		// CUT (upgrades): upgradeLabels[i].setString(names[i]);

	// CUT (upgrades): selectedTower = type;
	// CUT (upgrades): upgradesVisible = true;
// CUT (upgrades): }

// CUT (upgrades): void Gui::hideUpgrades()
// CUT (upgrades): {
	// CUT (upgrades): selectedTower = TowerType::None;
	// CUT (upgrades): upgradesVisible = false;
// CUT (upgrades): }

// CUT (upgrades): void Gui::drawUpgradePanel()
// CUT (upgrades): {
	// CUT (upgrades): if (!upgradesVisible)
		// CUT (upgrades): return;
	// CUT (upgrades): for (int i = 0; i < 3; i++)
	// CUT (upgrades): {
		// CUT (upgrades): window.draw(upgradeSlots[i]);
		// CUT (upgrades): window.draw(upgradeLabels[i]);
	// CUT (upgrades): }
// CUT (upgrades): }

void Gui::drawGameOver()
{
	window.draw(gameOverOverlay);
	window.draw(gameOverText);
	window.draw(restartButton);
	window.draw(restartText);
}

void Gui::drawWin()
{
	window.draw(gameOverOverlay);
	window.draw(winText);
	window.draw(restartButton);
	window.draw(restartText);
}

void Gui::update(Vector2f newMousePos)
{
	mousePos = newMousePos;

	updateHover(menuButton);
	updateTowerButton(gunTowerLogo, TowerType::Gun);
	// CUT (flamethrower): updateTowerButton(flamethrowerTowerLogo, TowerType::Flamethrower);
	updateTowerButton(wallTowerLogo, TowerType::Wall);

	if (dragging) // checks if currently dragging a tower
		dragGhost.setPosition(mousePos); // Ghosted icon follows cursor

	if (restartVisible) // Restart button turns lighter when hovered
		restartButton.setFillColor(isHovering(restartButton) ? Color(255, 255, 150) : Color::Yellow);

	// CUT (upgrades): if (upgradesVisible) // Looped statement for hovering over upgrades
		// CUT (upgrades): for (int i = 0; i < 3; i++)
			// CUT (upgrades): updateHover(upgradeSlots[i]);
}

//--------------------------------------------- Screen interaction

bool Gui::isHovering(const RectangleShape& button) const
{
	return button.getGlobalBounds().contains(mousePos);
}

void Gui::handleEvent(const sf::Event& event)
{
	// While the win / game over screen is up, only the restart button can be clicked
	if (restartVisible) {
		if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>())
			if (press->button == sf::Mouse::Button::Left && isHovering(restartButton))
				restartRequested = true;
		return;
	}

	if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>())
	{
		if (press->button == sf::Mouse::Button::Left)
		{
			if (isHovering(menuButton)) {
				menuRequested = true;
			}
			else if (isHovering(gunTowerLogo)) {
				if (canAfford(TowerType::Gun))
					startDrag(TowerType::Gun);
			}
			// CUT (flamethrower): else if (isHovering(flamethrowerTowerLogo)) {
				// CUT (flamethrower): if (canAfford(TowerType::Flamethrower))
					// CUT (flamethrower): startDrag(TowerType::Flamethrower);
			// CUT (flamethrower): }
			else if (isHovering(wallTowerLogo)) {
				if (canAfford(TowerType::Wall))
					startDrag(TowerType::Wall);
			}

			// CUT (upgrades): if (upgradesVisible) {
				// CUT (upgrades): for (int i = 0; i < 3; i++) {
					// CUT (upgrades): if (isHovering(upgradeSlots[i]))
						// CUT (upgrades): upgradeClicked = i;
				// CUT (upgrades): }
			// CUT (upgrades): }
		}
	}
	else if (const auto* release = event.getIf<sf::Event::MouseButtonReleased>())
	{
		if (release->button == sf::Mouse::Button::Left && dragging) // Checks if icon was being dragged and placed (released m1 click)
		{
			dragging = false;

			// Checks if the drop is above the interface (initial palcement validity: placement validity for the tiles done in spawn class)
			if (mousePos.y < 819.f) {
				dropReady = true;
				droppedTower = draggedTower;
				dropPosition = mousePos;
			}
			draggedTower = TowerType::None;
		}
	}
}

bool Gui::takeRestartRequest()
{
	bool wasRequested = restartRequested;
	restartRequested = false;
	return wasRequested;
}

bool Gui::takeMenuRequest()
{
	bool wasRequested = menuRequested;
	menuRequested = false;
	return wasRequested;
}

bool Gui::takeDrop(TowerType& type, Vector2f& position)
{
	if (!dropReady) {
		return false;
	}

	type = droppedTower;
	position = dropPosition;
	dropReady = false;
	return true;
}

int Gui::getTowerCost(TowerType type) const
{
	// Return values to be changed depending on the prices we want
	switch (type)
	{
	case TowerType::Gun: return 50;
	// CUT (flamethrower): case TowerType::Flamethrower: return 100;
	case TowerType::Wall: return 25;
	default: return 0;
	}
}

bool Gui::canAfford(TowerType type) const
{
	return xpCount >= getTowerCost(type);
}

// CUT (upgrades): int Gui::takeUpgradeClick()
// CUT (upgrades): {
	// CUT (upgrades): int slot = upgradeClicked;
	// CUT (upgrades): upgradeClicked = -1;
	// CUT (upgrades): return slot;
// CUT (upgrades): }

void Gui::reset()
{
	setxpCount(0);
	setBaseHealth(3);
	setWaveNum(1);
	dragging = false;
	dropReady = false;
	menuRequested = false;
	// CUT (upgrades): upgradeClicked = -1;
	draggedTower = TowerType::None;
	restartVisible = false;
	restartRequested = false;
	// CUT (upgrades): hideUpgrades();
}


