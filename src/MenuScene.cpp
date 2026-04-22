#include "MenuScene.h"
#include <cmath>

MenuScene::MenuScene(sf::Font& f, std::function<void(int)> sw)
    : font(f), switchScene(sw)
{
    title.setFont(font);
    title.setString("Algorithm Visualizer");
    title.setCharacterSize(36);
    title.setFillColor(Colors::TextPrimary);
    title.setStyle(sf::Text::Bold);
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    title.setPosition(WIN_W / 2.f, 60.f);

    subtitle.setFont(font);
    subtitle.setString("Interactive Tree & Graph Algorithm Visualization");
    subtitle.setCharacterSize(14);
    subtitle.setFillColor(Colors::TextSecondary);
    tb = subtitle.getLocalBounds();
    subtitle.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    subtitle.setPosition(WIN_W / 2.f, 100.f);

    // Card-style buttons for each algorithm
    struct MenuItem {
        std::string name;
        std::string desc;
        sf::Color accent;
    };
    std::vector<MenuItem> items = {
        {"AVL Tree",                "Self-balancing BST with LL/RR/LR/RL rotations", Colors::Accent},
        {"Min / Max Heap",          "Array-based heaps with heapify visualization",  Colors::Cyan},
        {"Graph Traversal",         "BFS and DFS with step-by-step animation",       Colors::Green},
        {"Minimum Spanning Tree",   "Kruskal's and Prim's algorithms",               Colors::Orange},
        {"Dijkstra's Shortest Path","Shortest path with edge relaxation",            Colors::Purple},
    };

    float cardW = 300.f, cardH = 75.f, gap = 14.f;
    float startY = 140.f;
    float startX = (WIN_W - (2 * cardW + gap)) / 2.f;

    for (size_t i = 0; i < items.size(); i++) {
        int col = (int)(i % 2);
        int row = (int)(i / 2);
        float x = startX + col * (cardW + gap);
        float y = startY + row * (cardH + gap);

        Button btn(font, items[i].name, {x, y}, {cardW, cardH},
                   Colors::BgCard, items[i].accent);
        btn.label.setCharacterSize(16);
        btn.label.setStyle(sf::Text::Bold);
        // Re-center after style change
        sf::FloatRect lb = btn.label.getLocalBounds();
        btn.label.setOrigin(lb.left + lb.width / 2.f, lb.top + lb.height / 2.f);
        btn.label.setPosition(x + cardW / 2.f, y + 25.f);

        int idx = (int)i;
        btn.onClick = [this, idx]() { switchScene(idx + 1); };
        buttons.push_back(btn);
        descriptions.push_back(items[i].desc);
    }
}

void MenuScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    for (auto& btn : buttons) btn.handleEvent(e, window);
}

void MenuScene::update(float dt) {
    animTimer += dt;
}

void MenuScene::render(sf::RenderWindow& window) {
    // Background gradient effect (using overlapping rectangles)
    window.clear(Colors::BgDark);

    // Decorative floating circles
    for (int i = 0; i < 6; i++) {
        sf::CircleShape c(30.f + i * 15.f);
        c.setOrigin(c.getRadius(), c.getRadius());
        float phase = animTimer * 0.3f + i * 1.1f;
        c.setPosition(
            150.f + i * 150.f + std::sin(phase) * 30.f,
            500.f + std::cos(phase * 0.7f + i) * 40.f
        );
        sf::Color col = Colors::Accent;
        col.a = (sf::Uint8)(15 + i * 3);
        c.setFillColor(col);
        window.draw(c);
    }

    // Title with subtle glow
    sf::Text glow = title;
    glow.setFillColor(sf::Color(100, 140, 255, 30));
    glow.setPosition(title.getPosition().x + 2, title.getPosition().y + 2);
    window.draw(glow);
    window.draw(title);
    window.draw(subtitle);

    // Render cards
    for (size_t i = 0; i < buttons.size(); i++) {
        buttons[i].render(window);

        // Description text below the button title
        sf::Text desc;
        desc.setFont(font);
        desc.setString(descriptions[i]);
        desc.setCharacterSize(11);
        desc.setFillColor(Colors::TextSecondary);
        sf::Vector2f bpos = buttons[i].shape.getPosition();
        sf::Vector2f bsz = buttons[i].shape.getSize();
        sf::FloatRect db = desc.getLocalBounds();
        desc.setOrigin(db.left + db.width / 2.f, db.top);
        desc.setPosition(bpos.x + bsz.x / 2.f, bpos.y + 46.f);
        window.draw(desc);
    }

    // Footer
    sf::Text footer;
    footer.setFont(font);
    footer.setString("C++ | SFML 2.6 | Data Structures & Algorithms");
    footer.setCharacterSize(12);
    footer.setFillColor(Colors::TextDim);
    sf::FloatRect fb = footer.getLocalBounds();
    footer.setOrigin(fb.left + fb.width / 2.f, fb.top + fb.height / 2.f);
    footer.setPosition(WIN_W / 2.f, WIN_H - 30.f);
    window.draw(footer);
}
