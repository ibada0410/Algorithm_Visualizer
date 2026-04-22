#pragma once
#include "Common.h"
#include "UIElements.h"

class HeapScene : public Scene {
public:
    HeapScene(sf::Font& font, std::function<void()> goBack);
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void()> goBack;

    // UI
    Button backBtn, insertBtn, deleteBtn, clearBtn, toggleBtn;
    TextInput input;
    InfoPanel infoPanel;
    StatusBar statusBar;

    // Heap data
    std::vector<int> heap;
    bool isMinHeap = true;

    // Animation
    struct SwapAnim {
        int idx1, idx2;
        float progress;
        bool active;
    };
    SwapAnim currentSwap{0, 0, 0.f, false};
    std::queue<std::pair<int,int>> swapQueue;
    float animSpeed = 2.5f;
    std::vector<int> highlightedIndices;
    std::vector<std::string> logMessages;

    // Positions for tree layout
    std::vector<sf::Vector2f> nodePositions;
    std::vector<sf::Vector2f> targetPositions;

    // Operations
    void insertValue(int val);
    void deleteRoot();
    void computePositions();
    bool compare(int a, int b); // true if a should be above b
    void heapifyUp(int idx);
    void heapifyDown(int idx);
};
