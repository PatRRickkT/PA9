#include "Run.hpp"
#include <optional>
#include "UserLogin.hpp"
#include "Player.hpp"

void runMainMenu()
{
	const float W = 1920.0;
	const float H = 1080.0;

	RenderWindow window(VideoMode({ 1920, 1080}), "Tower Defense | Menu");
	window.setFramerateLimit(60);

	Font font;
	if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) { return;} // Loads in font

	AccountStore store("players.txt");
	Player player;
	MenuDisplay mainMenu(font, W, H);

	mainMenu.setTitle("Tower Defense");
	mainMenu.setLabel("Single Player");
	//mainMenu.setLabel("Co-op");
	mainMenu.setLabel("Infinite Mode");
	mainMenu.setLabel("Quit");

	// TODO add author to title screen;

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
					if (*choice <= 2) // Single player and infinite mode both go to sign in
					{
						const GameMode modes[] = { GameMode::SinglePlayer, GameMode::Infinite };
						const char* titles[] = { "Single Player | Sign In", "Infinite Mode - Sign In" };
						mode = modes[*choice];
						signIn.setTitle(titles[*choice]);
						signIn.reset();

						state = ProgramState::SignIn;
					}
					else if (*choice == 3)
					{
						window.close();
					}
				}
				break;
		
			case ProgramState::SignIn:
			{
				auto action = signIn.handleEvent(*event);

				if (action == SignInScreen::Action::SignedIn || action == SignInScreen::Action::Guest)
				{
					player = signIn.player();
					state = ProgramState::Playing;
				}
				else if (action == SignInScreen::Action::Back)
				{
					state = ProgramState::MainMenu;
				}
				
				break;
			}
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
		
		case ProgramState::Playing:
			// GUI CODE GOES HERE FOR GAME
			break;
		}

		window.display();
	}

	if (state == ProgramState::Playing)
	{
		store.recordScore(player);
	}
}