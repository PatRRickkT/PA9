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
	case TowerType::Flamethrower: dragGhost.setTexture(&flameTexture, true); break;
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
	upgradeTitle(gameFont, "Upgrades", 50),
	upgradesVisible(false),
	selectedTower(TowerType::None),
	upgradeClicked(-1),
	gunCostText(gameFont, to_string(getTowerCost(TowerType::Gun)), 30),
	flameCostText(gameFont, to_string(getTowerCost(TowerType::Flamethrower)), 30),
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
	loadTexture(flameTexture, "FlameImage.png");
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
	towerInterfaceBase.setSize({ 720.f, 200.f});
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
	// Upgrade interface shapes & text
	upgradeInterfaceBase.setSize({ 1198.f, 200.f});
	upgradeInterfaceBase.setPosition({ 722.f, 880.f });
	upgradeInterfaceBase.setFillColor(Color::Yellow);
	upgradeInterfaceBase.setOutlineThickness(1);
	upgradeInterfaceBase.setOutlineColor(Color::Black);

	upgradeTitleBase.setSize({ 250.f, 60.f });
	upgradeTitleBase.setPosition({ 1670.f, 819.f });
	upgradeTitleBase.setFillColor(Color::Yellow);
	upgradeTitleBase.setOutlineThickness(1);
	upgradeTitleBase.setOutlineColor(Color::Black);

	upgradeTitle.setPosition({ 1700.f, 819.f });
	upgradeTitle.setFillColor(Color::Black);
	
	// Upgrade slots display when clicking on a tower
	for (int i = 0; i < 3; i++) // Loops through each of the 3 slots for all the upgrades. (Actual upgrades changed in showUpgrades())
	{
		upgradeSlots[i].setSize({ 150.f, 150.f });
		upgradeSlots[i].setPosition({ 780.f + i * 460.f, 905.f });
		upgradeSlots[i].setFillColor(Color::White);
		upgradeSlots[i].setOutlineColor(Color::Black);
		upgradeSlots[i].setOutlineThickness(1);

		upgradeLabels.emplace_back(gameFont, "", 24);  
		upgradeLabels[i].setFillColor(Color::Black);
		upgradeLabels[i].setPosition({ 788.f + i * 460.f, 965.f });
	}

	// ---------------------------------------------------------
	// Tower logos
	gunTowerLogo.setSize({ 150.f, 150.f });
	gunTowerLogo.setPosition({ 60.f, 910.f });
	gunTowerLogo.setTexture(&gunTexture, false);
	gunCostText.setPosition({ 65.f, 1020.f });
	gunCostText.setFillColor(Color::White);
	gunCostText.setOutlineColor(Color::Black);
	gunCostText.setOutlineThickness(2.f);

	flamethrowerTowerLogo.setSize({ 150.f, 150.f });
	flamethrowerTowerLogo.setPosition({ 280.f, 910.f });
	flamethrowerTowerLogo.setTexture(&flameTexture, false);
	flameCostText.setPosition({ 285.f, 1020.f });
	flameCostText.setFillColor(Color::White);
	flameCostText.setOutlineColor(Color::Black);
	flameCostText.setOutlineThickness(2.f);

	wallTowerLogo.setSize({ 150.f, 150.f });
	wallTowerLogo.setPosition({ 500.f, 910.f });
	wallTowerLogo.setTexture(&wallTexture, false);
	wallCostText.setPosition({ 505.f, 1020.f });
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
	drawUpgradePanel();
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
	window.draw(upgradeInterfaceBase);
	window.draw(towerTitleBase);
	window.draw(upgradeTitleBase);

	window.draw(towerTitle);
	window.draw(upgradeTitle);
}

void Gui::drawTowerLogos()
{
	window.draw(gunTowerLogo);
	window.draw(flamethrowerTowerLogo);
	window.draw(wallTowerLogo);
	window.draw(gunCostText);
	window.draw(flameCostText);
	window.draw(wallCostText);
}

void Gui::showUpgrades(TowerType type)
{
	const char* names[3] = { "", "", "" };

	switch (type)
	{
	case TowerType::Gun:
		names[0] = "Damage"; names[1] = "Fire Rate"; names[2] = "Range";
		break;
	case TowerType::Flamethrower:
		names[0] = "Damage"; names[1] = "Spray Angle"; names[2] = "Burn";
		break;
	case TowerType::Wall:
		names[0] = "Health"; names[1] = "Mine"; names[2] = "Electricity";
		break;
	default:
		hideUpgrades();
		return;
	}

	for (int i = 0; i < 3; i++)
		upgradeLabels[i].setString(names[i]);

	selectedTower = type;
	upgradesVisible = true;
}

void Gui::hideUpgrades()
{
	selectedTower = TowerType::None;
	upgradesVisible = false;
}

void Gui::drawUpgradePanel()
{
	if (!upgradesVisible)
		return;
	for (int i = 0; i < 3; i++)
	{
		window.draw(upgradeSlots[i]);
		window.draw(upgradeLabels[i]);
	}
}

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
	updateTowerButton(flamethrowerTowerLogo, TowerType::Flamethrower);
	updateTowerButton(wallTowerLogo, TowerType::Wall);

	if (dragging) // checks if currently dragging a tower
		dragGhost.setPosition(mousePos); // Ghosted icon follows cursor

	if (restartVisible) // Restart button turns lighter when hovered
		restartButton.setFillColor(isHovering(restartButton) ? Color(255, 255, 150) : Color::Yellow);

	if (upgradesVisible) // Looped statement for hovering over upgrades
		for (int i = 0; i < 3; i++)
			updateHover(upgradeSlots[i]);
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
			else if (isHovering(flamethrowerTowerLogo)) {
				if (canAfford(TowerType::Flamethrower))
					startDrag(TowerType::Flamethrower);
			}
			else if (isHovering(wallTowerLogo)) {
				if (canAfford(TowerType::Wall))
					startDrag(TowerType::Wall);
			}

			if (upgradesVisible) {
				for (int i = 0; i < 3; i++) {
					if (isHovering(upgradeSlots[i]))
						upgradeClicked = i;
				}
			}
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
	case TowerType::Flamethrower: return 100;
	case TowerType::Wall: return 25;
	default: return 0;
	}
}

bool Gui::canAfford(TowerType type) const
{
	return xpCount >= getTowerCost(type);
}

int Gui::takeUpgradeClick()
{
	int slot = upgradeClicked;
	upgradeClicked = -1;
	return slot;
}

void Gui::reset()
{
	setxpCount(0);
	setBaseHealth(3);
	setWaveNum(1);
	dragging = false;
	dropReady = false;
	menuRequested = false;
	upgradeClicked = -1;
	draggedTower = TowerType::None;
	restartVisible = false;
	restartRequested = false;
	hideUpgrades();
}


