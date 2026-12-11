#include "Run.hpp"
#include <optional>
#include "UserLogin.hpp"
#include "Player.hpp"

void runMainMenu()
{
	const float W = 1920.0;
	const float H = 1080.0;

	RenderWindow window(VideoMode({ W, H }), "Tower Defense | Menu");
	window.setFramerateLimit(60);

	Font font;

	MenuDisplay mainMenu(font, W, H);

	mainMenu.setTitle("Tower Defense");
	mainMenu.setLabel("Single Player");
	mainMenu.setLabel("Co-op");
	mainMenu.setLabel("Infinite Mode");
	mainMenu.setLabel("Quit");

	MenuDisplay signInMenu(font, W, H);
	signInMenu.setLabel("Sign In");
	signInMenu.setLabel("Play As Guest");
	signInMenu.setLabel("Back");

	// TODO set authors
	// TODO store info

	ProgramState state = ProgramState::MainMenu;
	GameMode mode = GameMode::SinglePlayer;

	SignInScreen signIn(font, store, W, H);

	Text screenText(font, "", 48);
	auto centerText = [](Text& t, float x, float y)
	{
		FloatRect b = t.getLocalBounds();
		t.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
		t.setPosition({ x, y });
	};

	while (window.isOpen())
	{
		while (const optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>()) // From claude to handle multiple framerates
			{
				window.close();
			}

			switch (state)
			{
			case ProgramState::MainMenu:
				if (auto choice = mainMenu.handleEvent(*event))
				{
					if (*choice == 0 || *choice == 1)
					{
						mode = (*choice == 0) ? GameMode::SinglePlayer : GameMode::Coop;
						//signIn.setTitle(*choice == 0 ? "Single Player - Sign in " : "Co-op Sign In");
						//signIn.reset();

						state = ProgramState::SignIn;
					}
					else if (*choice == 2)
					{
						window.close();
					}
				}
				break;
		
			case ProgramState::SignIn:
			
				auto action = signIn.handleEvent(*event);
				if (action == SignInScreen::Action::SignedIn || action == SignInScreen::Action::Guest)
				{
					player = signIn.player();
					state = ProgramState::Playing;
				}
				else if (action == SignInScreen::Action::Back)
					state = ProgramState::MainMenu;
				break;
			
			case ProgramState::Playing:
			

				// CODE FOR GAME PLAYING GOES HERE //

				if (const auto* key = event->getIf<sf::Event::KeyPressed>())
				{

					if (key->code == sf::Keyboard::Key::Escape)
					{
						store.recordScore(player); // guests are ignored by recordScore
						player = Player{};
						state = ProgramState::MainMenu;
					}
				}
				break;
			}
		}	

		window.clear(Color(20, 20, 40));

		switch (state)
		{
		case ProgramState::MainMenu:
			window.draw(mainMenu);
			break;
		case ProgramState::SignIn:
			window.draw(signIn);
			break;
		
		case ProgramState::Playing
			// GUI CODE GOES HERE FOR GAME
			break;
		}

		window.display();
	}

	if (state == GameState::Playing)
	{
		store.recordScore(player);
	}
}