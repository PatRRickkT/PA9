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

	Text leaderboardTitle(font, "Leaderboard", 100);
	centerText(leaderboardTitle, W / 2.f, H * 0.12f);

	Text backBtn(font, "Back", 48);
	backBtn.setFillColor(Color::Yellow);
	centerText(backBtn, W / 2.f, H * 0.88f);

	const float columnX[4] = { W * 0.30f, W * 0.36f, W * 0.62f, W * 0.76f };  
	vector<Text> columns;
	for (int i = 0; i < 4; ++i) 
	{
		columns.emplace_back(font, "", 36);
		columns[i].setPosition({ columnX[i], H * 0.25f });
	}

	auto openLeaderboard = [&]()
		{
			string text[4] = { "#\n", "Name\n", "Best XP\n", "Games\n" }; 
			vector<Account> top = store.leaderboard();

			for (size_t i = 0; i < top.size() && i < 10; ++i)
			{
				text[0] += to_string(i + 1) + "\n";
				text[1] += top[i].name + "\n";
				text[2] += to_string(top[i].bestXP) + "\n";
				text[3] += to_string(top[i].games) + "\n";
			}
			if (top.empty())
			{
				text[1] += "(no games played yet)\n";
			}

			for (size_t i = 0; i < 4; ++i) 
			{
				columns[i].setString(text[i]);
			}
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
			case ProgramState::Leaderboard:
			{
				const auto* key = event->getIf<Event::KeyPressed>();
				const auto* click = event->getIf<Event::MouseButtonPressed>();

				if ((key && (key->code == Keyboard::Key::Escape || key->code == Keyboard::Key::Enter)) ||
					(click && click->button == Mouse::Button::Left && backBtn.getGlobalBounds().contains(Vector2f(click->position))))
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