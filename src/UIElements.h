#pragma once
#include "Common.h"

// ─── Button ────────────────────────────────────────────────────────────────
class Button {
public:
    sf::RectangleShape shape;
    sf::Text label;
    std::function<void()> onClick;
    bool hovered = false;
    bool enabled = true;
    sf::Color baseColor;
    sf::Color hoverColor;
    sf::Color textColor;

    Button() = default;
    Button(const sf::Font& font, const std::string& text,
           sf::Vector2f pos, sf::Vector2f size,
           sf::Color base = Colors::BgCard,
           sf::Color hover = Colors::Accent);

    void setPosition(sf::Vector2f pos);
    void setSize(sf::Vector2f size);
    void setText(const std::string& text);
    bool handleEvent(const sf::Event& e, sf::RenderWindow& window);
    void render(sf::RenderTarget& target);
};

// ─── TextInput ─────────────────────────────────────────────────────────────
class TextInput {
public:
    sf::RectangleShape shape;
    sf::Text displayText;
    sf::Text placeholder;
    std::string value;
    bool focused = false;
    bool numbersOnly = true;

    TextInput() = default;
    TextInput(const sf::Font& font, const std::string& placeholderText,
              sf::Vector2f pos, sf::Vector2f size);

    bool handleEvent(const sf::Event& e, sf::RenderWindow& window);
    void render(sf::RenderTarget& target);
    int getInt(int def = 0) const;
    float getFloat(float def = 0.f) const;
    void clear();
};

// ─── InfoPanel ─────────────────────────────────────────────────────────────
class InfoPanel {
public:
    sf::RectangleShape bg;
    std::vector<std::pair<std::string, sf::Color>> lines;
    const sf::Font* font = nullptr;
    sf::Vector2f pos;
    float width;

    InfoPanel() = default;
    InfoPanel(const sf::Font& f, sf::Vector2f position, float w);

    void clear();
    void addLine(const std::string& text, sf::Color color = Colors::TextPrimary);
    void render(sf::RenderTarget& target);
};

// ─── StatusBar ─────────────────────────────────────────────────────────────
class StatusBar {
public:
    sf::RectangleShape bg;
    sf::Text text;
    float timer = 0.f;

    StatusBar() = default;
    StatusBar(const sf::Font& font);

    void show(const std::string& msg, sf::Color color = Colors::Green);
    void update(float dt);
    void render(sf::RenderTarget& target);
};
