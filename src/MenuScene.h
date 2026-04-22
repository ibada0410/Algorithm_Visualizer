#pragma once
#include "Common.h"
#include "UIElements.h"

class MenuScene : public Scene {
public:
    MenuScene(sf::Font& font, std::function<void(int)> switchScene);
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void(int)> switchScene;
    std::vector<Button> buttons;
    std::vector<std::string> descriptions;
    sf::Text title;
    sf::Text subtitle;
    float animTimer = 0.f;
};
