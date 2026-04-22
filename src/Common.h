#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <functional>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <climits>
#include <set>
#include <map>
#include <memory>
#include <numeric>
#include <iomanip>

// ─── Window & Layout Constants ─────────────────────────────────────────────
constexpr unsigned WIN_W = 1050;
constexpr unsigned WIN_H = 640;
constexpr float SIDEBAR_W = 240.f;
constexpr float TOPBAR_H  = 60.f;
constexpr float NODE_RADIUS = 22.f;

// ─── Color Palette (Premium Dark Theme) ────────────────────────────────────
namespace Colors {
    // Backgrounds
    inline const sf::Color BgDark       {18, 18, 30};
    inline const sf::Color BgPanel      {28, 28, 48};
    inline const sf::Color BgCard       {38, 38, 62};
    inline const sf::Color BgInput      {48, 48, 72};

    // Accents
    inline const sf::Color Accent       {100, 140, 255};      // Primary blue
    inline const sf::Color AccentHover  {130, 165, 255};
    inline const sf::Color Cyan         {0, 220, 220};
    inline const sf::Color Green        {80, 220, 120};
    inline const sf::Color Orange       {255, 160, 60};
    inline const sf::Color Red          {255, 80, 80};
    inline const sf::Color Purple       {180, 100, 255};
    inline const sf::Color Yellow       {255, 220, 80};
    inline const sf::Color Pink         {255, 100, 180};

    // Text
    inline const sf::Color TextPrimary  {230, 232, 240};
    inline const sf::Color TextSecondary{160, 164, 180};
    inline const sf::Color TextDim      {100, 104, 120};

    // Nodes & Edges
    inline const sf::Color NodeDefault  {60, 80, 160};
    inline const sf::Color NodeVisited  {80, 220, 120};
    inline const sf::Color NodeActive   {255, 160, 60};
    inline const sf::Color NodeHighlight{255, 80, 80};
    inline const sf::Color EdgeDefault  {80, 84, 110};
    inline const sf::Color EdgeHighlight{100, 140, 255};
    inline const sf::Color EdgeMST      {80, 220, 120};
}

// ─── Utility Functions ─────────────────────────────────────────────────────
inline float dist(sf::Vector2f a, sf::Vector2f b) {
    float dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline sf::Vector2f lerpV(sf::Vector2f a, sf::Vector2f b, float t) {
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t)};
}

inline sf::Color lerpColor(sf::Color a, sf::Color b, float t) {
    return sf::Color(
        (sf::Uint8)lerp(a.r, b.r, t),
        (sf::Uint8)lerp(a.g, b.g, t),
        (sf::Uint8)lerp(a.b, b.b, t),
        (sf::Uint8)lerp(a.a, b.a, t)
    );
}

inline float easeInOut(float t) {
    return t < 0.5f ? 2.f * t * t : 1.f - std::pow(-2.f * t + 2.f, 2.f) / 2.f;
}

// Draw a rounded rectangle (approximation using a convex shape)
inline sf::ConvexShape roundedRect(float x, float y, float w, float h, float r) {
    const int pts = 8;
    sf::ConvexShape shape;
    shape.setPointCount(pts * 4);
    for (int i = 0; i < pts; i++) {
        float angle = (float)i / pts * 90.f;
        float rad = angle * 3.14159f / 180.f;
        // Top-right
        shape.setPoint(i, {x + w - r + r * std::cos(rad), y + r - r * std::sin(rad)});
        // Top-left
        shape.setPoint(pts + i, {x + r - r * std::cos(3.14159f / 2.f - rad), y + r - r * std::sin(3.14159f / 2.f - rad)});
        // Bottom-left
        shape.setPoint(2 * pts + i, {x + r - r * std::cos(rad), y + h - r + r * std::sin(rad)});
        // Bottom-right
        shape.setPoint(3 * pts + i, {x + w - r + r * std::cos(3.14159f / 2.f - rad), y + h - r + r * std::sin(3.14159f / 2.f - rad)});
    }
    return shape;
}

// Draw a thick line (as a rotated rectangle)
inline void drawLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
                     sf::Color color, float thickness = 2.f) {
    sf::Vector2f d = b - a;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    if (len < 0.1f) return;
    sf::RectangleShape line({len, thickness});
    line.setPosition(a);
    line.setFillColor(color);
    line.setOrigin(0, thickness / 2.f);
    line.setRotation(std::atan2(d.y, d.x) * 180.f / 3.14159f);
    target.draw(line);
}

// Draw a circle node with text
inline void drawNode(sf::RenderTarget& target, sf::Vector2f pos, const std::string& label,
                     sf::Color fillColor, sf::Color outlineColor, const sf::Font& font,
                     float radius = NODE_RADIUS, unsigned charSize = 14) {
    // Glow effect
    sf::CircleShape glow(radius + 4.f);
    glow.setOrigin(radius + 4.f, radius + 4.f);
    glow.setPosition(pos);
    sf::Color glowC = fillColor;
    glowC.a = 40;
    glow.setFillColor(glowC);
    target.draw(glow);

    sf::CircleShape circle(radius);
    circle.setOrigin(radius, radius);
    circle.setPosition(pos);
    circle.setFillColor(fillColor);
    circle.setOutlineColor(outlineColor);
    circle.setOutlineThickness(2.f);
    target.draw(circle);

    sf::Text text;
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(charSize);
    text.setFillColor(Colors::TextPrimary);
    sf::FloatRect tb = text.getLocalBounds();
    text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    text.setPosition(pos);
    target.draw(text);
}

// Draw an arrow from a to b
inline void drawArrow(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
                      sf::Color color, float thickness = 2.f, float headSize = 10.f) {
    drawLine(target, a, b, color, thickness);
    sf::Vector2f d = b - a;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    if (len < 1.f) return;
    d /= len;
    sf::Vector2f perp(-d.y, d.x);
    sf::ConvexShape head(3);
    head.setPoint(0, b);
    head.setPoint(1, b - d * headSize + perp * headSize * 0.5f);
    head.setPoint(2, b - d * headSize - perp * headSize * 0.5f);
    head.setFillColor(color);
    target.draw(head);
}

// Draw edge weight label
inline void drawEdgeWeight(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
                           float weight, const sf::Font& font, sf::Color color) {
    sf::Vector2f mid = (a + b) / 2.f;
    sf::Vector2f d = b - a;
    sf::Vector2f perp(-d.y, d.x);
    float len = std::sqrt(perp.x * perp.x + perp.y * perp.y);
    if (len > 0.1f) {
        perp /= len;
        mid += perp * 14.f;
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << weight;
    sf::Text text;
    text.setFont(font);
    text.setString(oss.str());
    text.setCharacterSize(13);
    text.setFillColor(color);
    sf::FloatRect tb = text.getLocalBounds();
    text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    text.setPosition(mid);

    // Background pill
    sf::RectangleShape bg({tb.width + 10.f, tb.height + 8.f});
    bg.setOrigin(bg.getSize().x / 2.f, bg.getSize().y / 2.f);
    bg.setPosition(mid);
    bg.setFillColor({20, 20, 36, 200});
    target.draw(bg);
    target.draw(text);
}

// ─── Scene Interface ───────────────────────────────────────────────────────
class Scene {
public:
    virtual ~Scene() = default;
    virtual void handleEvent(const sf::Event& e, sf::RenderWindow& window) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
};
