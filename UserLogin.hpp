#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include <array>

using namespace std;
using namespace sf;

class SignInScreen : public Drawable
{
private:
	Font& font;
	float width;
	float height;

	Text title;
	Text message;
	vector<Text> labels;
	vector<Text> fieldText;
	array<RectangleShape, 2>boxes;

	AccountStore& store;      
	float cx;                 // horizontal center of the window
	float h;                  // window height
	float messageY_ = 0.f;

	Text title;
	Text message;
	Text userLabel, passLabel;
	Text userText, passText;
	Text signInBtn, newBtn, guestBtn, backBtn;
	RectangleShape userBox, passBox;

	std::string username_;
	std::string password_;
	bool onPassword_ = false;  
	Player player;

	void draw(RenderTarget& target, RenderStates labels) const override
	{
		target.draw(title, labels);
		target.draw(userLabel, labels);
		target.draw(userBox, labels);
		target.draw(userTex_, labels);
		target.draw(passLabel, labels);
		target.draw(passBox, labels);
		target.draw(passText, labels);
		target.draw(message, labels);
		target.draw(signInBtn, labels);
		target.draw(newBtn, labels);
		target.draw(guestBtn, labels);
		target.draw(backBtn, labels);
	}

	Action submit(bool create) //Claude helped
	{
		try
		{
			if (create)
				store.registerUser(username, password);         // throws std::invalid_argument
			Account acc = store.login(username, password);      // throws std::runtime_error

			player = Player{};
			player.name = acc.name;
			player.guest = false;
			return Action::SignedIn;
		}
		catch (const std::exception& e)
		{
			setMessage(e.what());
		}
		return Action::None;
	}

	static void centerText(Text& t, float x, float y)
	{
		FloatRect b = t.getLocalBounds();
		t.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
		t.setPosition({ x, y });
	}

	void setMessage(const string& s)
	{
		message.setString(s);
		centerText(message, cx, messageY);
	}

	void refresh()
	{
		userText.setString(username_ + (onPassword ? "" : "_"));
		passText.setString(string(password.size(), '*') + (onPassword ? "_" : ""));
		userBox.setOutlineColor(onPassword ? Color::White : Color::Yellow);
		passBox.setOutlineColor(onPassword ? Color::Yellow : Color::White);
	}

public:
	enum class Action {None, SignedIn, Guest, Back};

	SignInScreen(const sf::Font& font, AccountStore& store, float width, float height)
		: store(store), cx(width / 2.f), h(height),
		title(font, "Sign In", 80), message(font, "", 30),
		userLabel(font, "Username", 28), passLabel(font, "Password", 28),
		userText(font, "", 36), passText(font, "", 36),
		signInBtn(font, "Sign In", 40), newBtn(font, "New Account", 40),
		guestBtn(font, "Play as Guest", 40), backBtn(font, "Back", 40)
	{
		// Claude helped
		const float top = height * 0.30f;

		centerText(title, cx, height * 0.15f);

		userLabel.setPosition({ cx - 250.f, top });
		userBox.setPosition({ cx - 250.f, top + 40.f });
		passLabel.setPosition({ cx - 250.f, top + 130.f });
		passBox.setPosition({ cx - 250.f, top + 170.f });
		for (auto* box : { &userBox, &passBox })
		{
			box->setSize({ 500.f, 60.f });
			box->setFillColor(Color(35, 35, 65));
			box->setOutlineThickness(3.f);
		}
		userText.setPosition({ cx - 240.f, top + 48.f });
		passText.setPosition({ cx - 240.f, top + 178.f });

		message.setFillColor(Color(255, 100, 100));
		messageY = top + 280.f;

		centerText(signInBtn, cx, top + 360.f);
		centerText(newBtn, cx, top + 430.f);
		centerText(guestBtn, cx, top + 500.f);
		centerText(backBtn, cx, top + 570.f);

		refresh();
	}

	//Getters
	const Player& player() const { return player; }

	// Setters
	void setTitle(const string& title)
	{
		title.setString(title);
		centerText(title, cx, h * 0.15f);
	}

	void reset()
	{
		username.clear();
		password.clear();
		onPassword = false;
		player = Player{};
		setMessage("");
		refresh();
	}

	Action handleEvent(const sf::Event& event) //Claude helped
	{
		// Typing goes into whichever box is highlighted
		if (const auto* text = event.getIf<Event::TextEntered>())
		{
			string& field = onPassword ? password : username;
			if (text->unicode == 8)                                   // Backspace
			{
				if (!field.empty())
					field.pop_back();
			}
			else if (text->unicode >= 33 && text->unicode < 127 && field.size() < 20)
				field += static_cast<char>(text->unicode);            // no spaces
			refresh();
		}

		if (const auto* key = event.getIf<Event::KeyPressed>())
		{
			if (key->code == Keyboard::Key::Escape)
				return Action::Back;
			if (key->code == Keyboard::Key::Tab)
			{
				onPassword = !onPassword;
				refresh();
			}
		}

		// Mouse: click a box to type in it, click a button to use it
		if (const auto* click = event.getIf<Event::MouseButtonPressed>())
		{
			if (click->button == Mouse::Button::Left)
			{
				sf::Vector2f pos(click->position);

				if (userBox.getGlobalBounds().contains(pos)) { onPassword_ = false; refresh(); }
				if (passBox.getGlobalBounds().contains(pos)) { onPassword_ = true;  refresh(); }

				if (signInBtn.getGlobalBounds().contains(pos)) return submit(false);
				if (newBtn.getGlobalBounds().contains(pos))    return submit(true);
				if (guestBtn.getGlobalBounds().contains(pos))
				{
					player = Player{};
					return Action::Guest;
				}
				if (backBtn.getGlobalBounds().contains(pos))   return Action::Back;
			}
		}

		return Action::None;
	}
};