#include "Spawn.hpp"
#include "TowerType.hpp"


// 1st Gen AI Prompt: Im currently trying to create a map for my tower defense game. However, I want
// to be able to modify the map so it's not set. Here is the plan we have for it (I pasted the plan
// for spawn here). The 4 tiles I intend to use are path tiles (where enemies walk), grass tiles (towers are placed),
// spawn tile (spawn point for enemies) and a base tile. Can you give me some ideas on how to approach this?
// Reason: I wanted to find a flexible way for us to try out and test difference maps without having to completely
// hardcode graphics under the interface, but wasn't sure on how to approrach it.
// Response: Claude gave me 3 ideas. One idea was to let the user make the map during the start. The second was to
// hardcode multiple shapes into the window and then edit them in the code individually, and the last idea was 
// to create an array of characters, and convert them into the proper tile types, which is the option I chose
// considering how easy it would be for us to edit/make new maps.
Spawn::Spawn(RenderWindow& gameWindow) :
	window(gameWindow),
	rows(0),
	cols(0)
{
	// 32 columns, 12 rows
	// . = grass
	// # = path
	// S = enemy spawn     
	// B = base


	// 2d array. load map will read each character and convert each into the apporpirate tile type
	// If we wanna make multiple maps, we can make multiple layouts and adjust accordingly

	const vector<string> layout = {
		"................................", // row 0
		"................................", // row 1
		"................................", // row 2
		"................................", // row 3
		".....############...............", // row 4
		".#####..........#...............", // row 5
		".#..............#...............", // row 6 
		"S#..............###############B", // row 7
		"................................", // row 8
		"................................", // row 9
		"................................", // row 10
		"................................", // row 11
		"................................"  // row 12
	};

	loadMap(layout);

	// Tower textures
	if (!gunTowerTexture.loadFromFile("GunTower.png"))
		std::cerr << "Couldn't open GunTower.png" << std::endl;
	if (!gunTowerFlashTexture.loadFromFile("GunTowerFlash.png"))
		std::cerr << "Couldn't open GunTowerFlash.png" << std::endl;
}

void Spawn::loadMap(const vector<string>& layout)
{
	// Turning size of array into ints for rows and cols
	rows = static_cast<int>(layout.size());
	cols = static_cast<int>(layout[0].size());

	grid.assign(rows, vector<TileType>(cols, TileType::Grass));
	tileShapes.clear();

	for (int r = 0; r < rows; r++) // Loop to go through every row and column to read
								   // layout symbols
	{
		for (int c = 0; c < cols; c++)
		{
			char ch = (c < static_cast<int>(layout[r].size())) ? layout[r][c] : '.'; // Check if suitable size

			TileType type = TileType::Grass;
			Color color = Color(80, 170, 80); // Defaults tiles to grass

			// Checks symbol to see if a difference tile should be placed.
			if (ch == '#') { 
				type = TileType::Path;  
				color = Color(200, 170, 110); 
			}
			if (ch == 'S') { 
				type = TileType::Spawn; 
				color = Color(170, 50, 50); 
			}
			if (ch == 'B') {
				type = TileType::Base;
				color = Color(60, 80, 190); 
			}

			// Changes grid slot to appropriate type
			grid[r][c] = type;

			// Creates a title in the spot based on pixels
			RectangleShape tile({ TILE_SIZE, TILE_SIZE }); // Creates tile based on 60 x 60 pixels
			tile.setPosition({ c * TILE_SIZE, r * TILE_SIZE }); // Takes grid coordinate and converts to screen pixel (num of columns and rows * pixel size)
			tile.setFillColor(color);
			tile.setOutlineThickness(-1.f);
			tile.setOutlineColor(Color(0, 0, 0, 60));
			tileShapes.push_back(tile); // Saves all the titles into tile shape vector
									    // drawMap() uses for loop to go through vector
									    // and print the tiles in their apporpirate spots
		}
	}
}

bool Spawn::isOccupied(int curRow, int curCol) const
{
	for (const PlacedTower& t : towers) { // Loops through all the currently placed towers and their locations
		if (t.towerRow == curRow && t.towerCol == curCol) { // If same location found, return true for occupied
			return true;
		}
		
	}
	return false;
}

bool Spawn::canPlaceOn(TowerType type, TileType tile) const
{
	if (type == TowerType::Wall)
		return tile == TileType::Path;

	return tile == TileType::Grass;
}

void Spawn::drawMap()
{
	for (const RectangleShape& tile : tileShapes) // For loop to draw all tiles stored in tileShapes vector
		window.draw(tile);
}

TileType Spawn::getTile(int row, int col) const
{
	if (row < 0 || row >= rows || col < 0 || col >= cols)
		return TileType::Path; // Makes out of bound tiles not buildable just in case

	return grid[row][col];
}

bool Spawn::screenToTile(Vector2f position, int& row, int& col) const
{
	if (position.x < 0.f || position.y < 0.f)
		return false;

	// Turns pixel positions into the col/row in their in so things tick to a tile
	col = static_cast<int>(position.x / TILE_SIZE);
	row = static_cast<int>(position.y / TILE_SIZE);

	return row < rows && col < cols;
}


bool Spawn::placeTower(TowerType type, Vector2f screenPosition)
{
	int row,
		col;

	// Placement validation
	if (!screenToTile(screenPosition, row, col))
		return false; // invalid position/off the map
	if (!canPlaceOn(type, getTile(row, col)))
		return false; // Tower isn't being placed on it's appropriate tile (Path for wall, grass for others)
	if (isOccupied(row, col))
		return false; // Tower placed at current tile

	// Tower setup
	PlacedTower newTower;
	newTower.type = type;
	newTower.towerRow = row;
	newTower.towerCol = col;

	newTower.shape.setSize({ TILE_SIZE, TILE_SIZE });
	newTower.shape.setOrigin({ TILE_SIZE / 2.f, TILE_SIZE / 2.f }); // Origin at the center so the tower rotates in place
	newTower.shape.setPosition({ col * TILE_SIZE + TILE_SIZE / 2.f, row * TILE_SIZE + TILE_SIZE / 2.f }); // Snaps the tower to the tile's center
	newTower.shape.setOutlineThickness(-2.f);
	newTower.shape.setOutlineColor(Color::Black);
	
	switch (type) // Placeholder cases until we figure out images/sprites for towers
	{
	case TowerType::Gun:
		newTower.shape.setTexture(&gunTowerTexture, true);
		newTower.shape.setFillColor(Color::White); // White keeps the texture's own colors
		newTower.shape.setOutlineThickness(0.f);
		break;
	case TowerType::Flamethrower: newTower.shape.setFillColor(Color(230, 120, 30)); break;
	case TowerType::Wall:         newTower.shape.setFillColor(Color(120, 80, 40));  break;
	default: return false;
	}

	if (type == TowerType::Gun) {
		int centerX = static_cast<int>(col * TILE_SIZE + TILE_SIZE / 2.f);
		int centerY = static_cast<int>(row * TILE_SIZE + TILE_SIZE / 2.f);
		newTower.logic = std::make_unique<GunTower>(centerX, centerY);
	}

	towers.push_back(std::move(newTower)); // unique_ptr can't be copied, only moved
	return true; 
}

void Spawn::drawTowers()
{
	for (const PlacedTower& t : towers) // For loop for iterating through all placed towers
		window.draw(t.shape);
}

void Spawn::clearTowers()
{
	towers.clear();
}

void Spawn::updateTileHighlight(Vector2f mousePos, bool dragging, TowerType type)
{
	RectangleShape invalid;
	invalid.setSize({ 60.f,60.f });
	invalid.setFillColor(Color::Red);

	RectangleShape valid;
	valid.setSize({ 60.f,60.f });
	valid.setFillColor(Color::Green);

	if (dragging) {

		int row, col;

		if (screenToTile(mousePos, row, col)) {
			if (canPlaceOn(type, getTile(row, col))) {
				valid.setPosition({ col * TILE_SIZE, row * TILE_SIZE });
				window.draw(valid);
			}
			else {
				invalid.setPosition({ col * TILE_SIZE, row * TILE_SIZE });
				window.draw(invalid);
			}
		}
	}
}

vector<Vector2i> Spawn::buildSpawnPoint() const
{
	vector<Vector2i> waypoints;
	Vector2i current{ -1, -1 };

	for (int r = 0; r < rows; r++) { // locate spawn tile
		for (int c = 0; c < cols; c++) {
			if (grid[r][c] == TileType::Spawn) {
				current = { c, r }; // x = cols, y = rows
				break;
			}
		}
		if (current.x != -1) { //x val of spawn tile found
			break;
		}
	}

	if (current.x == -1) { //no spawn tile
		return waypoints;
	}

	vector<vector<bool>> visited(rows, vector<bool>(cols, false));


	const Vector2i directions[4] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} }; // right, left, down, up

	// 2. Follow the path until reaching the end
	while (true) {
		waypoints.push_back(current);
		visited[current.y][current.x] = true;

		
		if (grid[current.y][current.x] == TileType::Base) { // stop when base tile 
			break;
		}

		bool foundNext = false;

		for (const auto& dir : directions) { // for each direction in directions
			int nextC = current.x + dir.x; // next column
			int nextR = current.y + dir.y; // next row

			// check grid bounds first, prevent out-of-range crashes
			if (nextR >= 0 && nextR < rows && nextC >= 0 && nextC < cols) {
				TileType nextTile = grid[nextR][nextC];

				if (!visited[nextR][nextC] &&
					(nextTile == TileType::Path || nextTile == TileType::Base)) { 
					current = { nextC, nextR }; // move current to new unvistited tile
					foundNext = true; // found next waypoint
					break;
				}
			}
		}

		// exit if dead-end or no unvisited path tiles remain
		if (!foundNext) {
			break;
		}
	}

	return waypoints; // return for each set found
}

void Spawn::updateTowers(float dt, vector<std::unique_ptr<Entity>>& enemies) //Claude Helped
{
	for (PlacedTower& t : towers)
	{
		// Muzzle flash: count down and switch back to the idle texture when it ends
		if (t.flashTimer > 0.f) {
			t.flashTimer -= dt;
			if (t.flashTimer <= 0.f && t.type == TowerType::Gun)
				t.shape.setTexture(&gunTowerTexture);
		}

		if (!t.logic)
			continue; // flamethrower and wall currently not implemented

		t.logic->updateCooldown(dt);
		if (!t.logic->isReady())
			continue; // checks if cooldown is ready, if not, shot will not be made.

		for (auto& e : enemies)
		{
			if (!e->isAlive()) // Checks if the current targetted entity is alive. If not, conitnue and shot won't be made
				continue;

			Vector2f p = e->getPosition();
			if (t.logic->inRange(static_cast<int>(p.x), static_cast<int>(p.y)))
			{
				e->damageTaken(true, t.logic->getDamage()); // Applies damage to entity
				t.logic->startCooldown(); // Restarts gun cooldown
				if (t.type == TowerType::Gun) { // Shows the muzzle flash for a moment
					t.shape.setTexture(&gunTowerFlashTexture);

					// Turn the barrel toward the enemy. The image's barrel points up,
					// and angle() is measured from the right, so add 90 degrees.
					Vector2f toEnemy = p - t.shape.getPosition();
					if (toEnemy != Vector2f{ 0.f, 0.f })
						t.shape.setRotation(toEnemy.angle() + sf::degrees(90.f));
					t.flashTimer = FLASH_TIME;
				}
				std::cout << "Hit! enemy health: " << e->getHealth() << "\n"; // temporary console output to check damage values
				break; // the gun hits one enemy per shot
			}
		}
	}
}

