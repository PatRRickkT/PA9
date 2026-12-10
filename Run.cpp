#include "Run.hpp"
#include <optional>
#include "Run.hpp"

int runMainMenu()
{
	const float W = 1920.0;
	const float H = 1080.0;

	RenderWindow window(VideoMode({ W, H }), "Tower Defense | Menu");
	window.setFramerateLimit(60);

	Font font;

	MenuDisplay menu(font, W, H);

	menu.setTitle("Tower Defense");
	menu.setLabel("Single Player");
	menu.setLabel("Co-op");
	menu.setLabel("Quit");

	// TODO set authors

	ProgramState state = ProgramState::Menu;

}