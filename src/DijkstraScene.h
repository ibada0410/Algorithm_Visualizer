#pragma once
#include "Common.h"
#include "UIElements.h"

class DijkstraScene : public Scene {
public:
    DijkstraScene(sf::Font& font, std::function<void()> goBack);
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void()> goBack;

    // UI
    Button backBtn, runBtn, clearBtn, resetBtn, addEdgeBtn, sampleBtn;
    TextInput fromInput, toInput, weightInput;
    InfoPanel infoPanel;
    StatusBar statusBar;

    // Graph
    struct DNode {
        int id;
        sf::Vector2f pos;
        sf::Color color;
        float dist;
        int prev;
        bool finalized;
    };
    struct DEdge {
        int from, to;
        float weight;
        sf::Color color;
        bool inSPT;
        bool relaxed;
    };
    std::vector<DNode> nodes;
    std::vector<DEdge> edges;
    int nextId = 0;
    int sourceNode = 0;

    // Interaction
    int draggingNode = -1;

    // Animation
    struct DijkStep {
        enum Type { SELECT_NODE, RELAX_EDGE, UPDATE_DIST, FINALIZE, DONE };
        Type type;
        int nodeId;
        int edgeIdx;
        float newDist;
        std::string message;
    };
    std::queue<DijkStep> animQueue;
    float stepTimer = 0.f;
    float stepDelay = 0.7f;
    bool animating = false;
    std::vector<std::string> logMessages;

    // Algorithm
    void runDijkstra();
    void resetStates();
    void loadSampleGraph();

    // Helpers
    int findNodeAt(sf::Vector2f pos);
    bool hasEdge(int from, int to);
};
