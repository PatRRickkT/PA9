#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <memory>
#include "GunTower.hpp"
#include "Entity.h"
#include "TowerType.hpp"
#include "Wall.hpp"
using sf::RenderWindow;
using sf::RectangleShape;
using sf::Color;
using sf::Vector2i;
using sf::Vector2f;
using std::string;
using std::vector;


struct PlacedTower { // Information for placing towers
	TowerType type;
	int towerRow,
		towerCol;
	RectangleShape shape;
	std::unique_ptr<Tower> logic; // Stores the logic for the towers.
	float flashTimer = 0.f; // Seconds left showing the muzzle flash texture (gun tower)
};

enum class TileType {
	Grass,   // Tower placement tiles
	Path,    // Enemy walking path tiles
	Spawn,   // Enemy spawnpoint tiles
	Base,     // Player base tiles
	Wall
};

class Spawn
{
private:
	//----------------------------- Data members
	// Program constants
	RenderWindow& window;

	int rows;
	int cols;
	vector<vector<TileType>> grid;   // Double vector acting as the map grid
	vector<RectangleShape> tileShapes; // Vector for stroing tile shapes
	vector<PlacedTower> towers; // Vector for tracking placed towers

	// Tower textures
	sf::Texture gunTowerTexture;      // Gun tower idle
	sf::Texture gunTowerFlashTexture; // Gun tower while firing
	static constexpr float FLASH_TIME = 0.1f; // How long the muzzle flash shows after a shot

	//----------------------------- Helper Functions
	void loadMap(const vector<string>& layout); // Builds grid and tileShapes from a text layout

	bool isOccupied(int row, int col) const; // Checks if tower is already on a tile. Returns true if there is

	bool canPlaceOn(TowerType type, TileType tile) const; // Checks if a tower can be placed on a certain tile (Path for wall, Grass for gun and flame)

public:
	bool isWall = false; //wall marker
	// Standard functions
	Spawn(RenderWindow& gameWindow);
	static constexpr float TILE_SIZE = 60.f;

	//---------------------------------------------------------
	// Map
	void drawMap(); // Draws every tile

	// Tower Placement
	TileType getTile(int curRow, int curCol) const; // Returns the tile type at a grid position (Used for checking if towers can be placed on a tile)
	void setTile(int curRow, int curCol, TileType newTile); // replace tile w char of choosing at r,c
	bool screenToTile(Vector2f position, int& row, int& col) const; // Converts a screen position to a grid position for map generationo
	bool placeTower(TowerType type, Vector2f screenPosition); // Places a tower onto the screen. Returns true if successfully placed.
	void drawTowers(); // Draws all the palced towers.
	void clearTowers(); // Removes every placed tower (used when restarting)

	// Misc
	void updateTileHighlight(Vector2f mousePos, bool dragging, TowerType type); // While dragging tower for placement, highlights valid/invalid spots

	vector<Vector2i> buildSpawnPoint() const; // Constructs the spawnpoint of the entities depending on where S/Spawnpoint tile is on map

	void updateTowers(float dt, vector<std::unique_ptr<Entity>>& enemies); // Reloads towers and shoots enemies in range

	//vector<Vector2f> findWallPos(vector<string> map) const; // find 'W' tile type on '#' path
	void damageWall(int row, int collumn, double damage);
};

