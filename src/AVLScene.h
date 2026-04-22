#pragma once
#include "Common.h"
#include "UIElements.h"

// ─── AVL Tree Node ─────────────────────────────────────────────────────────
struct AVLNode {
    int key;
    int height = 1;
    int bf = 0; // balance factor
    AVLNode* left = nullptr;
    AVLNode* right = nullptr;
    sf::Vector2f pos;       // current display position
    sf::Vector2f targetPos; // target display position
    sf::Color color;
    bool highlighted = false;
};

class AVLScene : public Scene {
public:
    AVLScene(sf::Font& font, std::function<void()> goBack);
    ~AVLScene();
    void handleEvent(const sf::Event& e, sf::RenderWindow& window) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font& font;
    std::function<void()> goBack;

    // UI
    Button backBtn;
    Button insertBtn;
    Button deleteBtn;
    Button clearBtn;
    TextInput input;
    InfoPanel infoPanel;
    StatusBar statusBar;

    // AVL Tree
    AVLNode* root = nullptr;
    std::string lastRotation;
    std::vector<std::string> logMessages;

    // Animation
    struct AnimStep {
        enum Type { HIGHLIGHT, ROTATE, INSERT, REBALANCE, DONE };
        Type type;
        int nodeKey;
        std::string message;
        sf::Color color;
    };
    std::queue<AnimStep> animQueue;
    float animTimer = 0.f;
    float animSpeed = 0.6f;
    bool animating = false;

    // AVL operations
    int getHeight(AVLNode* n);
    int getBF(AVLNode* n);
    void updateHeight(AVLNode* n);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, int key);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* deleteNode(AVLNode* node, int key);
    void destroyTree(AVLNode* node);

    // Layout
    void computeLayout(AVLNode* node, float x, float y, float hSpacing, int depth);
    void updatePositions(AVLNode* node, float dt);

    // Rendering
    void renderTree(sf::RenderTarget& target, AVLNode* node);
    void renderEdges(sf::RenderTarget& target, AVLNode* node);
};
