#include "AVLScene.h"

AVLScene::AVLScene(sf::Font& f, std::function<void()> back)
    : font(f), goBack(back)
{
    float sx = 15.f, sy = 70.f;
    backBtn = Button(font, "< Back", {sx, 15.f}, {80.f, 36.f}, Colors::BgCard, Colors::Accent);
    backBtn.onClick = [this]() { goBack(); };

    input = TextInput(font, "Value", {sx, sy}, {SIDEBAR_W - 30.f, 34.f});
    sy += 44.f;
    float halfW = (SIDEBAR_W - 30.f - 10.f) / 2.f; // two buttons + 10px gap
    insertBtn = Button(font, "Insert", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Green);
    insertBtn.onClick = [this]() {
        if (animating) return;
        int val = input.getInt(INT_MIN);
        if (val == INT_MIN) { statusBar.show("Enter a valid number", Colors::Red); return; }
        logMessages.clear();
        root = insert(root, val);
        computeLayout(root, SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, 90.f, 180.f, 0);
        statusBar.show("Inserted " + std::to_string(val), Colors::Green);
        input.clear();
    };

    deleteBtn = Button(font, "Delete", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Red);
    deleteBtn.onClick = [this]() {
        if (animating) return;
        int val = input.getInt(INT_MIN);
        if (val == INT_MIN) { statusBar.show("Enter a valid number", Colors::Red); return; }
        logMessages.clear();
        root = deleteNode(root, val);
        computeLayout(root, SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, 90.f, 180.f, 0);
        statusBar.show("Deleted " + std::to_string(val), Colors::Orange);
        input.clear();
    };

    sy += 44.f;
    clearBtn = Button(font, "Clear Tree", {sx, sy}, {SIDEBAR_W - 30.f, 34.f}, Colors::BgCard, Colors::Orange);
    clearBtn.onClick = [this]() {
        destroyTree(root);
        root = nullptr;
        logMessages.clear();
        statusBar.show("Tree cleared", Colors::Orange);
    };

    sy += 54.f;
    infoPanel = InfoPanel(font, {sx, sy}, SIDEBAR_W - 30.f);
    statusBar = StatusBar(font);
}

AVLScene::~AVLScene() { destroyTree(root); }

// ─── AVL Operations ────────────────────────────────────────────────────────

int AVLScene::getHeight(AVLNode* n) { return n ? n->height : 0; }

int AVLScene::getBF(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

void AVLScene::updateHeight(AVLNode* n) {
    if (n) {
        n->height = 1 + std::max(getHeight(n->left), getHeight(n->right));
        n->bf = getBF(n);
    }
}

AVLNode* AVLScene::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    logMessages.push_back("Right Rotation on node " + std::to_string(y->key));
    return x;
}

AVLNode* AVLScene::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    logMessages.push_back("Left Rotation on node " + std::to_string(x->key));
    return y;
}

AVLNode* AVLScene::insert(AVLNode* node, int key) {
    if (!node) {
        AVLNode* n = new AVLNode();
        n->key = key;
        n->color = Colors::NodeActive;
        n->highlighted = true;
        logMessages.push_back("Inserted node " + std::to_string(key));
        return n;
    }

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else {
        logMessages.push_back("Duplicate key " + std::to_string(key) + " ignored");
        return node;
    }

    updateHeight(node);
    int balance = getBF(node);

    // LL Case
    if (balance > 1 && key < node->left->key) {
        logMessages.push_back("LL Imbalance at node " + std::to_string(node->key) + " (BF=" + std::to_string(balance) + ")");
        lastRotation = "LL";
        return rotateRight(node);
    }
    // RR Case
    if (balance < -1 && key > node->right->key) {
        logMessages.push_back("RR Imbalance at node " + std::to_string(node->key) + " (BF=" + std::to_string(balance) + ")");
        lastRotation = "RR";
        return rotateLeft(node);
    }
    // LR Case
    if (balance > 1 && key > node->left->key) {
        logMessages.push_back("LR Imbalance at node " + std::to_string(node->key) + " (BF=" + std::to_string(balance) + ")");
        lastRotation = "LR";
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // RL Case
    if (balance < -1 && key < node->right->key) {
        logMessages.push_back("RL Imbalance at node " + std::to_string(node->key) + " (BF=" + std::to_string(balance) + ")");
        lastRotation = "RL";
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

AVLNode* AVLScene::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left) current = current->left;
    return current;
}

AVLNode* AVLScene::deleteNode(AVLNode* node, int key) {
    if (!node) {
        logMessages.push_back("Node " + std::to_string(key) + " not found");
        return nullptr;
    }

    if (key < node->key)
        node->left = deleteNode(node->left, key);
    else if (key > node->key)
        node->right = deleteNode(node->right, key);
    else {
        logMessages.push_back("Found node " + std::to_string(key) + " for deletion");
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            if (!temp) {
                delete node;
                return nullptr;
            } else {
                *node = *temp;
                delete temp;
            }
        } else {
            AVLNode* temp = minValueNode(node->right);
            node->key = temp->key;
            logMessages.push_back("Replaced with inorder successor " + std::to_string(temp->key));
            node->right = deleteNode(node->right, temp->key);
        }
    }

    updateHeight(node);
    int balance = getBF(node);

    // LL
    if (balance > 1 && getBF(node->left) >= 0) {
        logMessages.push_back("LL Imbalance at " + std::to_string(node->key));
        return rotateRight(node);
    }
    // LR
    if (balance > 1 && getBF(node->left) < 0) {
        logMessages.push_back("LR Imbalance at " + std::to_string(node->key));
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // RR
    if (balance < -1 && getBF(node->right) <= 0) {
        logMessages.push_back("RR Imbalance at " + std::to_string(node->key));
        return rotateLeft(node);
    }
    // RL
    if (balance < -1 && getBF(node->right) > 0) {
        logMessages.push_back("RL Imbalance at " + std::to_string(node->key));
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLScene::destroyTree(AVLNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

// ─── Layout ────────────────────────────────────────────────────────────────

void AVLScene::computeLayout(AVLNode* node, float x, float y, float hSpacing, int depth) {
    if (!node) return;
    node->targetPos = {x, y};
    float childSpacing = hSpacing / 1.8f;
    float vertGap = 60.f;
    if (node->left) computeLayout(node->left, x - childSpacing, y + vertGap, childSpacing, depth + 1);
    if (node->right) computeLayout(node->right, x + childSpacing, y + vertGap, childSpacing, depth + 1);
}

void AVLScene::updatePositions(AVLNode* node, float dt) {
    if (!node) return;
    float speed = 6.f;
    node->pos.x += (node->targetPos.x - node->pos.x) * speed * dt;
    node->pos.y += (node->targetPos.y - node->pos.y) * speed * dt;

    // Fade highlight
    if (node->highlighted) {
        node->color = lerpColor(node->color, Colors::NodeDefault, dt * 2.f);
        if (dist(node->pos, node->targetPos) < 1.f) {
            float diff = std::abs((int)node->color.r - (int)Colors::NodeDefault.r) +
                         std::abs((int)node->color.g - (int)Colors::NodeDefault.g) +
                         std::abs((int)node->color.b - (int)Colors::NodeDefault.b);
            if (diff < 10) node->highlighted = false;
        }
    }

    // Color by balance factor
    if (!node->highlighted) {
        int bf = std::abs(node->bf);
        if (bf >= 2) node->color = Colors::Red;
        else if (bf == 1) node->color = Colors::NodeDefault;
        else node->color = Colors::NodeDefault;
    }

    updatePositions(node->left, dt);
    updatePositions(node->right, dt);
}

// ─── Event / Update / Render ───────────────────────────────────────────────

void AVLScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    backBtn.handleEvent(e, window);
    insertBtn.handleEvent(e, window);
    deleteBtn.handleEvent(e, window);
    clearBtn.handleEvent(e, window);
    if (input.handleEvent(e, window)) {
        // Enter pressed -> insert
        insertBtn.onClick();
    }
}

void AVLScene::update(float dt) {
    updatePositions(root, dt);
    statusBar.update(dt);
}

void AVLScene::render(sf::RenderWindow& window) {
    window.clear(Colors::BgDark);

    // Sidebar
    sf::RectangleShape sidebar({SIDEBAR_W, (float)WIN_H});
    sidebar.setFillColor(Colors::BgPanel);
    window.draw(sidebar);

    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("AVL Tree");
    title.setCharacterSize(22);
    title.setFillColor(Colors::Accent);
    title.setStyle(sf::Text::Bold);
    title.setPosition(110.f, 18.f);
    window.draw(title);

    backBtn.render(window);
    input.render(window);
    insertBtn.render(window);
    deleteBtn.render(window);
    clearBtn.render(window);

    // Info panel - show log messages
    infoPanel.clear();
    infoPanel.addLine("Operations Log:", Colors::Accent);
    for (size_t i = logMessages.size(); i > 0 && i > logMessages.size() - 12; i--) {
        sf::Color c = Colors::TextSecondary;
        if (logMessages[i-1].find("LL") != std::string::npos ||
            logMessages[i-1].find("RR") != std::string::npos ||
            logMessages[i-1].find("LR") != std::string::npos ||
            logMessages[i-1].find("RL") != std::string::npos)
            c = Colors::Orange;
        if (logMessages[i-1].find("Inserted") != std::string::npos) c = Colors::Green;
        if (logMessages[i-1].find("Deleted") != std::string::npos ||
            logMessages[i-1].find("Found") != std::string::npos) c = Colors::Red;
        infoPanel.addLine(logMessages[i-1], c);
    }
    infoPanel.render(window);

    // Render tree in main area
    if (root) {
        // Initialize positions if first time
        if (root->pos.x == 0.f && root->pos.y == 0.f) {
            computeLayout(root, SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, 90.f, 180.f, 0);
            // Set initial positions to target
            std::function<void(AVLNode*)> initPos = [&](AVLNode* n) {
                if (!n) return;
                n->pos = n->targetPos;
                initPos(n->left);
                initPos(n->right);
            };
            initPos(root);
        }
        renderEdges(window, root);
        renderTree(window, root);
    } else {
        sf::Text hint;
        hint.setFont(font);
        hint.setString("Enter a number and click Insert\nto build your AVL tree");
        hint.setCharacterSize(16);
        hint.setFillColor(Colors::TextDim);
        sf::FloatRect hb = hint.getLocalBounds();
        hint.setOrigin(hb.left + hb.width / 2.f, hb.top + hb.height / 2.f);
        hint.setPosition(SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, WIN_H / 2.f);
        window.draw(hint);
    }

    statusBar.render(window);
}

void AVLScene::renderEdges(sf::RenderTarget& target, AVLNode* node) {
    if (!node) return;
    if (node->left) {
        drawLine(target, node->pos, node->left->pos, Colors::EdgeDefault, 2.f);
        renderEdges(target, node->left);
    }
    if (node->right) {
        drawLine(target, node->pos, node->right->pos, Colors::EdgeDefault, 2.f);
        renderEdges(target, node->right);
    }
}

void AVLScene::renderTree(sf::RenderTarget& target, AVLNode* node) {
    if (!node) return;
    renderTree(target, node->left);
    renderTree(target, node->right);

    // Determine color
    sf::Color fill = node->color;
    sf::Color outline = Colors::Accent;
    if (node->highlighted) outline = Colors::Orange;
    if (std::abs(node->bf) >= 2) { fill = Colors::Red; outline = Colors::Yellow; }

    drawNode(target, node->pos, std::to_string(node->key), fill, outline, font);

    // Balance factor label
    sf::Text bfText;
    bfText.setFont(font);
    bfText.setString("BF:" + std::to_string(node->bf));
    bfText.setCharacterSize(10);
    sf::Color bfCol = (std::abs(node->bf) >= 2) ? Colors::Red : Colors::TextDim;
    bfText.setFillColor(bfCol);
    sf::FloatRect bb = bfText.getLocalBounds();
    bfText.setOrigin(bb.left + bb.width / 2.f, bb.top);
    bfText.setPosition(node->pos.x, node->pos.y + NODE_RADIUS + 4.f);
    target.draw(bfText);

    // Height label
    sf::Text hText;
    hText.setFont(font);
    hText.setString("h:" + std::to_string(node->height));
    hText.setCharacterSize(10);
    hText.setFillColor(Colors::TextDim);
    sf::FloatRect hb = hText.getLocalBounds();
    hText.setOrigin(hb.left + hb.width / 2.f, hb.top);
    hText.setPosition(node->pos.x, node->pos.y + NODE_RADIUS + 16.f);
    target.draw(hText);
}
