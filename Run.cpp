#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Run.hpp"
#include "MainMenu.hpp"
#include "gameLoop.h"
#include "Player.hpp"

void run()
{
	std::srand(static_cast<unsigned>(std::time(0)));
	RenderWindow window(VideoMode({ 1920, 1080 }), "Tower Defense");
	window.setFramerateLimit(60);

	Font font;
	if (!font.openFromFile("BBHBogle-Regular.ttf"))
	{
		std::cerr << "Error Loading font\n";
		return;
	}

	AccountStore store("players.txt");

	while (window.isOpen())
	{
		MenuResult choice = runMainMenu(window, font, store);
		if (choice.quit)
		{
			break;
		}

		if (runGame(window, font, store, choice.player, choice.mode) == GameResult::Quit)
		{
			break;
		}
	}

	if (window.isOpen())
	{
		window.close();
	}
}