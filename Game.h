#pragma once
#include "Entity.h"
#include <ctime>

class Game {
private:
	bool mIsRunning;
	sf::VideoMode mVideoMode;
	sf::RenderWindow* mWindow;
	bool mEndGame;

	void initWindow();
	void initVariables();

public:
	Game();
	~Game();

	const bool isRunning() const;

	//core functions:
	void update();
	void render();
	void pollEvents(); //track input changes and window events
};