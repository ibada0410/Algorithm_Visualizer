#pragma once
#include "Common.h"
#include "UIElements.h"

class MSTScene : public Scene {
public:
    MSTScene(sf::Font& font, std::function<void()> goBack);
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void()> goBack;

    // UI
    Button backBtn, kruskalBtn, primBtn, clearBtn, resetBtn, addEdgeBtn, sampleBtn;
    TextInput fromInput, toInput, weightInput;
    InfoPanel infoPanel;
    StatusBar statusBar;

    // Graph
    struct MNode {
        int id;
        sf::Vector2f pos;
        sf::Color color;
    };
    struct MEdge {
        int from, to;
        float weight;
        sf::Color color;
        bool inMST = false;
        bool considered = false;
    };
    std::vector<MNode> nodes;
    std::vector<MEdge> edges;
    int nextId = 0;

    // Interaction
    int draggingNode = -1;
    int selectedStart = 0;

    // Animation
    struct MSTStep {
        enum Type { CONSIDER_EDGE, ACCEPT_EDGE, REJECT_EDGE, DONE };
        Type type;
        int edgeIdx;
        std::string message;
    };
    std::queue<MSTStep> animQueue;
    float stepTimer = 0.f;
    float stepDelay = 0.8f;
    bool animating = false;
    float totalCost = 0.f;
    std::vector<std::string> logMessages;

    // Algorithms
    void runKruskal();
    void runPrim();
    void resetStates();
    void loadSampleGraph();

    // Union-Find for Kruskal's
    std::vector<int> parent, rankUF;
    int findSet(int x);
    void unionSets(int a, int b);

    // Helpers
    int findNodeAt(sf::Vector2f pos);
    bool hasEdge(int from, int to);
};
