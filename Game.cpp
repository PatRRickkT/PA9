#include "Game.h"

void Game::initWindow()
{
	mVideoMode = sf::VideoMode({800, 600});
	mWindow->create(mVideoMode, "GAME", sf::Style::Close | sf::Style::Titlebar);
}

void Game::initVariables()
{
	this->mEndGame = false;
	this->mIsRunning = true;
	this->mWindow = nullptr;
}

Game::Game()
{
	this->initVariables();
	this->initWindow();
}

Game::~Game()
{
	delete this->mWindow;
}

const bool Game::isRunning() const
{
	return mWindow->isOpen();
}

void Game::pollEvents()
{
	while (const std::optional event = mWindow->pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			mWindow->close();
		} 

		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
			if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
				mWindow->close();
			}
		}

	}
}

void Game::update()
{
	this->pollEvents();
}

void Game::render()
{
	mWindow->clear();

	//Render

	mWindow->display();
}
