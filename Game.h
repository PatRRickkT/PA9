#pragma once
#include "Entity.h"

class Game {
private:
	bool mIsRunning;
	sf::VideoMode mVideoMode;
	sf::RenderWindow* mRender;
	bool endGame;

public:
	Game();
	~Game() {}

};