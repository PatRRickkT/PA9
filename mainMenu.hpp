#pragma once

#include "Player.hpp"
#include "gameLoop.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include <string>

using namespace std;
using namespace sf;

enum class ProgramState { MainMenu, SignIn, SignInEntry, Playing, Leaderboard };

class MenuDisplay : public Drawable
{
private:
    const Font& font;
    Text windowTitle;
    vector<Text> labels;
    float width;
    float height;
    size_t selected = 0;

    void draw(RenderTarget& target, RenderStates states) const override
    {
        target.draw(windowTitle, states);

        for (const auto& label : labels)
        {
            target.draw(label, states);
        }

    }

    void centerText(Text& t, float x, float y) // Centers any text that needs to be printed to the screen
    {
        FloatRect b = t.getLocalBounds();
        t.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
        t.setPosition({ x, y });
    };

    void layout()
    {
        windowTitle.setCharacterSize(static_cast<unsigned>(height * 0.11f)); // title size scales with the window height
        centerText(windowTitle, width / 2.f, height * 0.2f); // title near the top

        for (size_t i = 0; i < labels.size(); ++i)
        {
            labels[i].setCharacterSize(static_cast<unsigned>(height * .06));
            centerText(labels[i], width / 2.f, height * 0.45f + i * height * 0.11f); // each label is lower than the one before
        }

        updateColors();
    };

    void updateColors()
    {
        for (size_t i = 0; i < labels.size(); ++i)
        {
            labels[i].setFillColor(i == selected ? Color::Yellow : Color::White);
        }
    }

public:
    MenuDisplay(const Font& font, float width, float height)
        : font(font), windowTitle(font, "", 64), width(width), height(height) {
    }

    // Getters
    float getWidth() const { return width; }
    float getHeight() const { return height; }
    size_t getSelected() const { return selected; }

    // Setters
    void setSize(float w, float h) { width = w; height = h; layout(); }
    void setTitle(const string& title) { windowTitle.setString(title); layout(); }
    void setLabel(const string& label) { labels.emplace_back(font, label, 32); layout(); }

    // Keyboard and mouse input, claude helped
    optional<size_t> handleEvent(const Event& event)
    {
        if (labels.empty())
        {
            return nullopt;
        }

        if (const auto* key = event.getIf<Event::KeyPressed>())
        {
            if (key->code == Keyboard::Key::Up)
            {
                selected = (selected + labels.size() - 1) % labels.size();
                updateColors();
            }
            else if (key->code == Keyboard::Key::Down)
            {
                selected = (selected + 1) % labels.size();
                updateColors();
            }
            else if (key->code == Keyboard::Key::Enter)
            {
                return selected;
            }
        }

        if (const auto* move = event.getIf<Event::MouseMoved>())
        {
            Vector2f pos(move->position);
            for (size_t i = 0; i < labels.size(); ++i)
            {
                if (labels[i].getGlobalBounds().contains(pos))
                {
                    selected = i;
                    updateColors();
                }
            }
        }

        if (const auto* click = event.getIf<Event::MouseButtonPressed>())
        {
            if (click->button == Mouse::Button::Left)
            {
                Vector2f pos(click->position);
                for (std::size_t i = 0; i < labels.size(); ++i)
                {
                    if (labels[i].getGlobalBounds().contains(pos))
                    {
                        return i;
                    }
                }
            }
        }

        return nullopt;
    }
};

struct MenuResult
{
    bool quit = false;
    GameMode mode = GameMode::SinglePlayer;
    Player player;
};

MenuResult runMainMenu(RenderWindow& window, const Font& font, AccountStore& store);