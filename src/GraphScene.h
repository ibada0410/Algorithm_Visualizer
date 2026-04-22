#pragma once
#include "Common.h"
#include "UIElements.h"

struct GNode {
    int id;
    sf::Vector2f pos;
    sf::Color color;
    std::string label;
    enum State { UNVISITED, QUEUED, VISITING, VISITED };
    State state = UNVISITED;
};

struct GEdge {
    int from, to;
    float weight;
    sf::Color color;
    bool highlighted = false;
};

class GraphScene : public Scene {
public:
    GraphScene(sf::Font& font, std::function<void()> goBack);
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void()> goBack;

    // UI
    Button backBtn, bfsBtn, dfsBtn, clearBtn, resetBtn, addEdgeBtn;
    TextInput fromInput, toInput;
    InfoPanel infoPanel;
    StatusBar statusBar;

    // Graph
    std::vector<GNode> nodes;
    std::vector<GEdge> edges;
    int nextId = 0;

    // Interaction
    int draggingNode = -1;
    int selectedStart = -1;
    bool edgeMode = false;
    int edgeFrom = -1;

    // Traversal animation
    struct TraversalStep {
        enum Type { VISIT, QUEUE, DONE, EDGE_HIGHLIGHT };
        Type type;
        int nodeId;
        int edgeIdx;
        std::string message;
    };
    std::queue<TraversalStep> traversalQueue;
    float stepTimer = 0.f;
    float stepDelay = 0.6f;
    bool traversing = false;
    std::vector<int> traversalOrder;
    std::vector<std::string> logMessages;

    // Algorithms
    void runBFS(int startNode);
    void runDFS(int startNode);
    void resetStates();

    // Helpers
    int findNodeAt(sf::Vector2f pos);
    bool hasEdge(int from, int to);
};
