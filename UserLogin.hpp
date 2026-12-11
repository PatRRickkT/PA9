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

	void draw(RenderTarget& target, RenderStates states) const override
	{
		target.draw(title, states);
		target.draw(userLabel_, states);
		target.draw(userBox_, states);
		target.draw(userText_, states);
		target.draw(passLabel_, states);
		target.draw(passBox_, states);
		target.draw(passText_, states);
		target.draw(message_, states);
		target.draw(signInBtn_, states);
		target.draw(newBtn_, states);
		target.draw(guestBtn_, states);
		target.draw(backBtn_, states);
	}
public:
	enum class Action {None, SignedIn, Guest, Back};


};