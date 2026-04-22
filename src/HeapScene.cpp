#include "HeapScene.h"

HeapScene::HeapScene(sf::Font& f, std::function<void()> back)
    : font(f), goBack(back)
{
    float sx = 15.f, sy = 70.f;
    backBtn = Button(font, "< Back", {sx, 15.f}, {80.f, 36.f}, Colors::BgCard, Colors::Accent);
    backBtn.onClick = [this]() { goBack(); };

    toggleBtn = Button(font, "Min Heap", {sx + 90.f, 15.f}, {100.f, 36.f}, Colors::BgCard, Colors::Cyan);
    toggleBtn.onClick = [this]() {
        isMinHeap = !isMinHeap;
        toggleBtn.setText(isMinHeap ? "Min Heap" : "Max Heap");
        heap.clear();
        logMessages.clear();
        nodePositions.clear();
        targetPositions.clear();
        statusBar.show(isMinHeap ? "Switched to Min Heap" : "Switched to Max Heap", Colors::Cyan);
    };

    input = TextInput(font, "Value", {sx, sy}, {SIDEBAR_W - 30.f, 34.f});
    sy += 44.f;

    float halfW = (SIDEBAR_W - 30.f - 10.f) / 2.f;
    insertBtn = Button(font, "Insert", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Green);
    insertBtn.onClick = [this]() {
        if (currentSwap.active) return;
        int val = input.getInt(INT_MIN);
        if (val == INT_MIN) { statusBar.show("Enter a valid number", Colors::Red); return; }
        insertValue(val);
        input.clear();
    };

    deleteBtn = Button(font, "Delete Root", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Red);
    deleteBtn.onClick = [this]() {
        if (currentSwap.active || heap.empty()) return;
        deleteRoot();
    };

    sy += 44.f;
    clearBtn = Button(font, "Clear Heap", {sx, sy}, {SIDEBAR_W - 30.f, 34.f}, Colors::BgCard, Colors::Orange);
    clearBtn.onClick = [this]() {
        heap.clear();
        logMessages.clear();
        nodePositions.clear();
        targetPositions.clear();
        statusBar.show("Heap cleared", Colors::Orange);
    };

    sy += 54.f;
    infoPanel = InfoPanel(font, {sx, sy}, SIDEBAR_W - 30.f);
    statusBar = StatusBar(font);
}

bool HeapScene::compare(int a, int b) {
    return isMinHeap ? (a < b) : (a > b);
}

void HeapScene::insertValue(int val) {
    heap.push_back(val);
    logMessages.push_back("Inserted " + std::to_string(val));
    computePositions();
    // Initialize new node position
    if (nodePositions.size() < heap.size()) {
        sf::Vector2f startPos = {SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, 50.f};
        nodePositions.push_back(startPos);
    }
    heapifyUp((int)heap.size() - 1);
    statusBar.show("Inserted " + std::to_string(val), Colors::Green);
}

void HeapScene::heapifyUp(int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (compare(heap[idx], heap[parent])) {
            logMessages.push_back("Swap " + std::to_string(heap[idx]) + " <-> " + std::to_string(heap[parent]) + " (heapify-up)");
            swapQueue.push({idx, parent});
            std::swap(heap[idx], heap[parent]);
            idx = parent;
        } else {
            break;
        }
    }
    computePositions();
}

void HeapScene::deleteRoot() {
    if (heap.empty()) return;
    logMessages.push_back("Deleting root: " + std::to_string(heap[0]));

    if (heap.size() == 1) {
        heap.clear();
        nodePositions.clear();
        targetPositions.clear();
        statusBar.show("Root deleted, heap empty", Colors::Orange);
        return;
    }

    swapQueue.push({0, (int)heap.size() - 1});
    logMessages.push_back("Swap root " + std::to_string(heap[0]) + " <-> " + std::to_string(heap.back()));
    std::swap(heap[0], heap.back());
    heap.pop_back();

    heapifyDown(0);
    computePositions();
    while (nodePositions.size() > heap.size()) nodePositions.pop_back();
    statusBar.show("Root deleted", Colors::Orange);
}

void HeapScene::heapifyDown(int idx) {
    int n = (int)heap.size();
    while (true) {
        int best = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        if (left < n && compare(heap[left], heap[best])) best = left;
        if (right < n && compare(heap[right], heap[best])) best = right;
        if (best != idx) {
            logMessages.push_back("Swap " + std::to_string(heap[idx]) + " <-> " + std::to_string(heap[best]) + " (heapify-down)");
            swapQueue.push({idx, best});
            std::swap(heap[idx], heap[best]);
            idx = best;
        } else {
            break;
        }
    }
}

void HeapScene::computePositions() {
    targetPositions.resize(heap.size());
    if (heap.empty()) return;

    // ── Calculate max depth of the heap ──
    int maxDepth = 0;
    {
        int tmp = (int)heap.size();
        while (tmp > 1) { tmp /= 2; maxDepth++; }
    }

    // ── Available drawing area ──
    float areaLeft  = SIDEBAR_W + 20.f;
    float areaWidth = (float)WIN_W - SIDEBAR_W - 40.f;
    float treeTop   = 80.f;
    float treeBot   = (float)WIN_H - 120.f;  // leave room for array at bottom
    float vertGap   = std::min(60.f, (treeBot - treeTop) / std::max(1, maxDepth));

    // ── Position each node: center within its level's equal partition ──
    for (size_t i = 0; i < heap.size(); i++) {
        int depth = 0;
        int tmp = (int)i + 1;
        while (tmp > 1) { tmp /= 2; depth++; }

        int levelStart = (1 << depth) - 1;
        int posInLevel = (int)i - levelStart;
        int levelSize  = 1 << depth;

        // Each level divides the full width into levelSize equal slots;
        // node sits at the centre of its slot.
        float slotWidth = areaWidth / (float)levelSize;
        float x = areaLeft + slotWidth * (posInLevel + 0.5f);
        float y = treeTop  + depth * vertGap;

        targetPositions[i] = {x, y};
    }

    // Ensure nodePositions vector matches heap size
    while (nodePositions.size() < heap.size()) {
        nodePositions.push_back(targetPositions[nodePositions.size()]);
    }
}

void HeapScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    backBtn.handleEvent(e, window);
    toggleBtn.handleEvent(e, window);
    insertBtn.handleEvent(e, window);
    deleteBtn.handleEvent(e, window);
    clearBtn.handleEvent(e, window);
    if (input.handleEvent(e, window)) {
        insertBtn.onClick();
    }
}

void HeapScene::update(float dt) {
    statusBar.update(dt);

    // Animate swap
    if (currentSwap.active) {
        currentSwap.progress += dt * animSpeed;
        if (currentSwap.progress >= 1.f) {
            currentSwap.progress = 1.f;
            currentSwap.active = false;
        }
    } else if (!swapQueue.empty()) {
        auto [a, b] = swapQueue.front();
        swapQueue.pop();
        if (a < (int)nodePositions.size() && b < (int)nodePositions.size()) {
            currentSwap = {a, b, 0.f, true};
            std::swap(nodePositions[a], nodePositions[b]);
        }
    }

    // Smoothly lerp nodes toward their target positions
    for (size_t i = 0; i < nodePositions.size() && i < targetPositions.size(); i++) {
        nodePositions[i].x += (targetPositions[i].x - nodePositions[i].x) * 5.f * dt;
        nodePositions[i].y += (targetPositions[i].y - nodePositions[i].y) * 5.f * dt;
    }
}

void HeapScene::render(sf::RenderWindow& window) {
    window.clear(Colors::BgDark);

    // ── Sidebar ──
    sf::RectangleShape sidebar({SIDEBAR_W, (float)WIN_H});
    sidebar.setFillColor(Colors::BgPanel);
    window.draw(sidebar);

    sf::Text title;
    title.setFont(font);
    title.setString(isMinHeap ? "Min Heap" : "Max Heap");
    title.setCharacterSize(20);
    title.setFillColor(Colors::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setPosition(200.f, 20.f);
    window.draw(title);

    backBtn.render(window);
    toggleBtn.render(window);
    input.render(window);
    insertBtn.render(window);
    deleteBtn.render(window);
    clearBtn.render(window);

    // ── Info panel (truncated array text) ──
    infoPanel.clear();
    {
        // Build a short array preview – truncate after ~28 chars
        std::string arrStr;
        for (size_t i = 0; i < heap.size(); i++) {
            std::string tok = (i ? ", " : "") + std::to_string(heap[i]);
            if (arrStr.size() + tok.size() > 28) { arrStr += " ..."; break; }
            arrStr += tok;
        }
        infoPanel.addLine("Array: [" + arrStr + "]", Colors::Cyan);
    }
    infoPanel.addLine("Size: " + std::to_string(heap.size()), Colors::TextSecondary);
    infoPanel.addLine("", Colors::TextDim);
    infoPanel.addLine("Operations:", Colors::Accent);
    for (size_t i = logMessages.size(); i > 0 && i > logMessages.size() - 6; i--) {
        sf::Color c = Colors::TextSecondary;
        if (logMessages[i-1].find("Swap") != std::string::npos) c = Colors::Orange;
        if (logMessages[i-1].find("Inserted") != std::string::npos) c = Colors::Green;
        if (logMessages[i-1].find("Deleting") != std::string::npos) c = Colors::Red;
        infoPanel.addLine(logMessages[i-1], c);
    }
    infoPanel.render(window);

    // ── Draw tree ──
    if (!heap.empty() && !nodePositions.empty()) {
        // Compute a dynamic node radius that shrinks when the tree is wide
        int maxDepth = 0;
        { int tmp = (int)heap.size(); while (tmp > 1) { tmp /= 2; maxDepth++; } }
        int widestLevel = 1 << maxDepth;
        float areaWidth = (float)WIN_W - SIDEBAR_W - 40.f;
        float slotWidth = areaWidth / (float)widestLevel;
        float dynRadius = std::min((float)NODE_RADIUS, slotWidth * 0.40f);
        dynRadius = std::max(dynRadius, 8.f);  // never smaller than 8px
        unsigned dynFontSize = (dynRadius >= 16.f) ? 14 : (dynRadius >= 12.f) ? 11 : 9;

        // Draw edges
        for (size_t i = 0; i < heap.size(); i++) {
            if (i >= nodePositions.size()) break;
            int left = 2 * (int)i + 1;
            int right = 2 * (int)i + 2;
            if (left < (int)heap.size() && left < (int)nodePositions.size())
                drawLine(window, nodePositions[i], nodePositions[left], Colors::EdgeDefault, 1.5f);
            if (right < (int)heap.size() && right < (int)nodePositions.size())
                drawLine(window, nodePositions[i], nodePositions[right], Colors::EdgeDefault, 1.5f);
        }

        // Draw nodes
        for (size_t i = 0; i < heap.size() && i < nodePositions.size(); i++) {
            sf::Color fill = Colors::NodeDefault;
            sf::Color outline = Colors::Accent;

            if (currentSwap.active && ((int)i == currentSwap.idx1 || (int)i == currentSwap.idx2)) {
                fill = Colors::NodeActive;
                outline = Colors::Yellow;
            }
            if (i == 0) {
                fill = isMinHeap ? sf::Color(40, 140, 140) : sf::Color(140, 40, 40);
            }

            drawNode(window, nodePositions[i], std::to_string(heap[i]),
                     fill, outline, font, dynRadius, dynFontSize);
        }

        // ── Array representation at bottom ──
        float arrY  = (float)WIN_H - 60.f;
        float arrX  = SIDEBAR_W + 10.f;
        float maxArrW = (float)WIN_W - SIDEBAR_W - 20.f;

        // How many cells fit comfortably (min 28px per cell)
        int maxCells = (int)(maxArrW / 28.f);
        int showCount = std::min((int)heap.size(), maxCells);

        float cellW = maxArrW / (float)showCount;
        cellW = std::min(cellW, 44.f);  // cap cell width

        sf::Text arrTitle;
        arrTitle.setFont(font);
        arrTitle.setString("Array:");
        arrTitle.setCharacterSize(11);
        arrTitle.setFillColor(Colors::TextSecondary);
        arrTitle.setPosition(arrX, arrY - 16.f);
        window.draw(arrTitle);

        for (int i = 0; i < showCount; i++) {
            sf::RectangleShape cell({cellW - 2.f, 28.f});
            cell.setPosition(arrX + i * cellW, arrY);
            cell.setFillColor(Colors::BgCard);
            cell.setOutlineColor(Colors::Accent);
            cell.setOutlineThickness(1.f);
            if (currentSwap.active && (i == currentSwap.idx1 || i == currentSwap.idx2))
                cell.setFillColor(Colors::NodeActive);
            window.draw(cell);

            sf::Text val;
            val.setFont(font);
            val.setString(std::to_string(heap[i]));
            val.setCharacterSize(10);
            val.setFillColor(Colors::TextPrimary);
            sf::FloatRect vb = val.getLocalBounds();
            val.setOrigin(vb.left + vb.width / 2.f, vb.top + vb.height / 2.f);
            val.setPosition(arrX + i * cellW + (cellW - 2.f) / 2.f, arrY + 14.f);
            window.draw(val);
        }
        // Overflow indicator
        if (showCount < (int)heap.size()) {
            sf::Text more;
            more.setFont(font);
            more.setString("+" + std::to_string((int)heap.size() - showCount) + " more");
            more.setCharacterSize(10);
            more.setFillColor(Colors::TextDim);
            more.setPosition(arrX + showCount * cellW + 4.f, arrY + 6.f);
            window.draw(more);
        }
    } else {
        sf::Text hint;
        hint.setFont(font);
        hint.setString("Enter a number and click Insert\nto build your heap");
        hint.setCharacterSize(16);
        hint.setFillColor(Colors::TextDim);
        sf::FloatRect hb = hint.getLocalBounds();
        hint.setOrigin(hb.left + hb.width / 2.f, hb.top + hb.height / 2.f);
        hint.setPosition(SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f, WIN_H / 2.f);
        window.draw(hint);
    }

    statusBar.render(window);
}
