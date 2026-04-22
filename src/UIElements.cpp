#include "UIElements.h"

// ═══════════════════════════════════════════════════════════════════════════
//  Button Implementation
// ═══════════════════════════════════════════════════════════════════════════

Button::Button(const sf::Font& font, const std::string& text,
               sf::Vector2f pos, sf::Vector2f size,
               sf::Color base, sf::Color hover)
    : baseColor(base), hoverColor(hover), textColor(Colors::TextPrimary)
{
    shape.setSize(size);
    shape.setPosition(pos);
    shape.setFillColor(base);
    shape.setOutlineColor(sf::Color(80, 84, 110, 80));
    shape.setOutlineThickness(1.f);

    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(14);
    label.setFillColor(textColor);
    // Center text
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    label.setPosition(pos.x + size.x / 2.f, pos.y + size.y / 2.f);
}

void Button::setPosition(sf::Vector2f pos) {
    shape.setPosition(pos);
    sf::Vector2f sz = shape.getSize();
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    label.setPosition(pos.x + sz.x / 2.f, pos.y + sz.y / 2.f);
}

void Button::setSize(sf::Vector2f size) {
    shape.setSize(size);
    sf::Vector2f pos = shape.getPosition();
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    label.setPosition(pos.x + size.x / 2.f, pos.y + size.y / 2.f);
}

void Button::setText(const std::string& text) {
    label.setString(text);
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2f sz = shape.getSize();
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    label.setPosition(pos.x + sz.x / 2.f, pos.y + sz.y / 2.f);
}

bool Button::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    hovered = shape.getGlobalBounds().contains(m) && enabled;

    if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
        if (hovered && onClick) {
            onClick();
            return true;
        }
    }
    return false;
}

void Button::render(sf::RenderTarget& target) {
    sf::Color fill = enabled ? (hovered ? hoverColor : baseColor) : sf::Color(40, 40, 55);
    shape.setFillColor(fill);
    if (hovered && enabled) {
        shape.setOutlineColor(Colors::Accent);
        shape.setOutlineThickness(1.5f);
    } else {
        shape.setOutlineColor(sf::Color(80, 84, 110, 60));
        shape.setOutlineThickness(1.f);
    }
    target.draw(shape);
    label.setFillColor(enabled ? textColor : Colors::TextDim);
    target.draw(label);
}

// ═══════════════════════════════════════════════════════════════════════════
//  TextInput Implementation
// ═══════════════════════════════════════════════════════════════════════════

TextInput::TextInput(const sf::Font& font, const std::string& placeholderText,
                     sf::Vector2f pos, sf::Vector2f size)
{
    shape.setSize(size);
    shape.setPosition(pos);
    shape.setFillColor(Colors::BgInput);
    shape.setOutlineColor(sf::Color(80, 84, 110, 100));
    shape.setOutlineThickness(1.f);

    displayText.setFont(font);
    displayText.setCharacterSize(14);
    displayText.setFillColor(Colors::TextPrimary);
    displayText.setPosition(pos.x + 8.f, pos.y + (size.y - 18.f) / 2.f);

    placeholder.setFont(font);
    placeholder.setString(placeholderText);
    placeholder.setCharacterSize(14);
    placeholder.setFillColor(Colors::TextDim);
    placeholder.setPosition(pos.x + 8.f, pos.y + (size.y - 18.f) / 2.f);
}

bool TextInput::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
        focused = shape.getGlobalBounds().contains(m);
    }

    if (focused && e.type == sf::Event::TextEntered) {
        sf::Uint32 c = e.text.unicode;
        if (c == 8 && !value.empty()) { // Backspace
            value.pop_back();
        } else if (c == 13) { // Enter
            return true; // Signal "submitted"
        } else if (c >= 32 && c < 127) {
            if (numbersOnly) {
                if ((c >= '0' && c <= '9') || c == '-' || c == '.') {
                    if (value.size() < 10) value += (char)c;
                }
            } else {
                if (value.size() < 20) value += (char)c;
            }
        }
        displayText.setString(value);
    }
    return false;
}

void TextInput::render(sf::RenderTarget& target) {
    shape.setOutlineColor(focused ? Colors::Accent : sf::Color(80, 84, 110, 100));
    shape.setOutlineThickness(focused ? 2.f : 1.f);
    target.draw(shape);
    if (value.empty()) {
        target.draw(placeholder);
    } else {
        target.draw(displayText);
    }
    // Cursor
    if (focused) {
        float cx = displayText.getPosition().x + displayText.getGlobalBounds().width + 2.f;
        float cy = shape.getPosition().y + 6.f;
        sf::RectangleShape cursor({1.5f, shape.getSize().y - 12.f});
        cursor.setPosition(cx, cy);
        cursor.setFillColor(Colors::Accent);
        target.draw(cursor);
    }
}

int TextInput::getInt(int def) const {
    try { return value.empty() ? def : std::stoi(value); }
    catch (...) { return def; }
}

float TextInput::getFloat(float def) const {
    try { return value.empty() ? def : std::stof(value); }
    catch (...) { return def; }
}

void TextInput::clear() {
    value.clear();
    displayText.setString("");
}

// ═══════════════════════════════════════════════════════════════════════════
//  InfoPanel Implementation
// ═══════════════════════════════════════════════════════════════════════════

InfoPanel::InfoPanel(const sf::Font& f, sf::Vector2f position, float w)
    : font(&f), pos(position), width(w)
{
    bg.setFillColor(Colors::BgCard);
    bg.setOutlineColor(sf::Color(80, 84, 110, 60));
    bg.setOutlineThickness(1.f);
}

void InfoPanel::clear() { lines.clear(); }

void InfoPanel::addLine(const std::string& text, sf::Color color) {
    lines.push_back({text, color});
}

void InfoPanel::render(sf::RenderTarget& target) {
    if (lines.empty()) return;
    float lineH = 17.f;
    float h = lines.size() * lineH + 16.f;
    bg.setPosition(pos);
    bg.setSize({width, h});
    target.draw(bg);

    for (size_t i = 0; i < lines.size(); i++) {
        sf::Text t;
        t.setFont(*font);
        t.setCharacterSize(11);
        t.setFillColor(lines[i].second);
        t.setPosition(pos.x + 8.f, pos.y + 8.f + i * lineH);

        // Truncate text to fit within panel width
        std::string str = lines[i].first;
        t.setString(str);
        float maxW = width - 16.f;
        while (t.getGlobalBounds().width > maxW && str.size() > 4) {
            str.resize(str.size() - 2);
            t.setString(str + "..");
        }

        target.draw(t);
    }
}

// ═══════════════════════════════════════════════════════════════════════════
//  StatusBar Implementation
// ═══════════════════════════════════════════════════════════════════════════

StatusBar::StatusBar(const sf::Font& font) {
    bg.setSize({(float)WIN_W, 30.f});
    bg.setPosition(0.f, (float)WIN_H - 30.f);
    bg.setFillColor(Colors::BgPanel);

    text.setFont(font);
    text.setCharacterSize(13);
    text.setFillColor(Colors::TextSecondary);
    text.setPosition(15.f, (float)WIN_H - 26.f);
}

void StatusBar::show(const std::string& msg, sf::Color color) {
    text.setString(msg);
    text.setFillColor(color);
    timer = 5.f;
}

void StatusBar::update(float dt) {
    if (timer > 0.f) {
        timer -= dt;
        if (timer < 1.f) {
            sf::Color c = text.getFillColor();
            c.a = (sf::Uint8)(255.f * std::max(0.f, timer));
            text.setFillColor(c);
        }
    }
}

void StatusBar::render(sf::RenderTarget& target) {
    if (timer > 0.f) {
        target.draw(bg);
        target.draw(text);
    }
}
