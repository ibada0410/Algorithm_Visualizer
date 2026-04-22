#include "Common.h"
#include "MenuScene.h"
#include "AVLScene.h"
#include "HeapScene.h"
#include "GraphScene.h"
#include "MSTScene.h"
#include "DijkstraScene.h"
#include <memory>

// ─── Helper: create a view that stretches the design resolution to fill
//     the entire window (no black bars, sidebar always flush with edges) ────
static sf::View getScaledView(unsigned /*windowW*/, unsigned /*windowH*/) {
    sf::View view(sf::FloatRect(0.f, 0.f, (float)WIN_W, (float)WIN_H));
    view.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 1.f));
    return view;
}

int main() {
    // Start the window at 85% of desktop resolution for a large initial view
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    unsigned initW = (unsigned)(desktop.width * 0.85f);
    unsigned initH = (unsigned)(desktop.height * 0.85f);

    sf::RenderWindow window(
        sf::VideoMode(initW, initH),
        "Algorithm Visualizer",
        sf::Style::Default   // gives minimize + maximize + close + resize
    );
    window.setFramerateLimit(60);

    // Set the initial scaled view
    window.setView(getScaledView(initW, initH));

    // Load font (use Windows system font)
    sf::Font font;
    bool fontLoaded = false;
    const char* fontPaths[] = {
        "C:\\Windows\\Fonts\\segoeui.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
        "C:\\Windows\\Fonts\\calibri.ttf",
        "C:\\Windows\\Fonts\\tahoma.ttf",
        "C:\\Windows\\Fonts\\verdana.ttf"
    };
    for (auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }
    if (!fontLoaded) {
        return -1;
    }

    // Scene management
    enum SceneType { MENU = 0, AVL = 1, HEAP = 2, GRAPH = 3, MST = 4, DIJKSTRA = 5 };
    std::unique_ptr<Scene> currentScene;

    std::function<void(int)> switchScene;
    std::function<void()> goBack;

    goBack = [&]() {
        currentScene = std::make_unique<MenuScene>(font, switchScene);
    };

    switchScene = [&](int scene) {
        switch (scene) {
            case AVL:      currentScene = std::make_unique<AVLScene>(font, goBack); break;
            case HEAP:     currentScene = std::make_unique<HeapScene>(font, goBack); break;
            case GRAPH:    currentScene = std::make_unique<GraphScene>(font, goBack); break;
            case MST:      currentScene = std::make_unique<MSTScene>(font, goBack); break;
            case DIJKSTRA: currentScene = std::make_unique<DijkstraScene>(font, goBack); break;
            default:       currentScene = std::make_unique<MenuScene>(font, switchScene); break;
        }
    };

    // Start with menu
    currentScene = std::make_unique<MenuScene>(font, switchScene);

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                goBack();

            // ── Handle resize: update the View so content scales to new size ──
            if (event.type == sf::Event::Resized) {
                window.setView(getScaledView(event.size.width, event.size.height));
            }

            // Convert pixel mouse coordinates to logical (design) coordinates
            // so that clicks land in the right place at any window size
            currentScene->handleEvent(event, window);
        }

        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f; // Clamp delta time

        currentScene->update(dt);

        // Clear letterbox bars to black, then draw content in the view area
        window.clear(sf::Color::Black);
        currentScene->render(window);
        window.display();
    }

    return 0;
}
