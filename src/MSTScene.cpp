#include "MSTScene.h"

MSTScene::MSTScene(sf::Font& f, std::function<void()> back)
    : font(f), goBack(back)
{
    float sx = 15.f, sy = 70.f;
    backBtn = Button(font, "< Back", {sx, 15.f}, {80.f, 36.f}, Colors::BgCard, Colors::Accent);
    backBtn.onClick = [this]() { goBack(); };

    // Edge creation
    float halfW = (SIDEBAR_W - 30.f - 10.f) / 2.f;
    float thirdW = (SIDEBAR_W - 30.f - 8.f) / 3.f;
    fromInput = TextInput(font, "Fr", {sx, sy}, {thirdW, 28.f});
    toInput = TextInput(font, "To", {sx + thirdW + 4.f, sy}, {thirdW, 28.f});
    weightInput = TextInput(font, "Wt", {sx + 2*(thirdW + 4.f), sy}, {thirdW, 28.f});
    sy += 34.f;
    addEdgeBtn = Button(font, "Add Edge", {sx, sy}, {SIDEBAR_W - 30.f, 28.f}, Colors::BgCard, Colors::Cyan);
    addEdgeBtn.onClick = [this]() {
        int f = fromInput.getInt(-1);
        int t = toInput.getInt(-1);
        float w = weightInput.getFloat(1.f);
        if (f < 0 || f >= (int)nodes.size() || t < 0 || t >= (int)nodes.size() || f == t) {
            statusBar.show("Invalid node IDs", Colors::Red);
            return;
        }
        if (hasEdge(f, t)) { statusBar.show("Edge already exists", Colors::Orange); return; }
        edges.push_back({f, t, w, Colors::EdgeDefault});
        edges.push_back({t, f, w, Colors::EdgeDefault});
        statusBar.show("Edge " + std::to_string(f) + "-" + std::to_string(t) + " w=" + std::to_string((int)w), Colors::Green);
        fromInput.clear(); toInput.clear(); weightInput.clear();
    };
    sy += 34.f;

    sampleBtn = Button(font, "Load Sample Graph", {sx, sy}, {SIDEBAR_W - 30.f, 30.f}, Colors::BgCard, Colors::Accent);
    sampleBtn.onClick = [this]() { loadSampleGraph(); };
    sy += 40.f;

    kruskalBtn = Button(font, "Kruskal's", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Orange);
    kruskalBtn.onClick = [this]() {
        if (animating || nodes.size() < 2) return;
        resetStates();
        runKruskal();
    };

    primBtn = Button(font, "Prim's", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Green);
    primBtn.onClick = [this]() {
        if (animating || nodes.size() < 2) return;
        resetStates();
        runPrim();
    };
    sy += 44.f;

    resetBtn = Button(font, "Reset", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Orange);
    resetBtn.onClick = [this]() {
        resetStates();
        while (!animQueue.empty()) animQueue.pop();
        animating = false;
        totalCost = 0.f;
        logMessages.clear();
    };

    clearBtn = Button(font, "Clear All", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Red);
    clearBtn.onClick = [this]() {
        nodes.clear(); edges.clear(); nextId = 0;
        logMessages.clear(); totalCost = 0.f;
        while (!animQueue.empty()) animQueue.pop();
        animating = false;
    };

    sy += 54.f;
    infoPanel = InfoPanel(font, {sx, sy}, SIDEBAR_W - 30.f);
    statusBar = StatusBar(font);
}

int MSTScene::findNodeAt(sf::Vector2f pos) {
    for (int i = (int)nodes.size() - 1; i >= 0; i--) {
        if (dist(pos, nodes[i].pos) < NODE_RADIUS + 5.f) return i;
    }
    return -1;
}

bool MSTScene::hasEdge(int from, int to) {
    for (auto& e : edges) {
        if (e.from == from && e.to == to) return true;
    }
    return false;
}

void MSTScene::resetStates() {
    for (auto& n : nodes) n.color = Colors::NodeDefault;
    for (auto& e : edges) {
        e.color = Colors::EdgeDefault;
        e.inMST = false;
        e.considered = false;
    }
}

// Union-Find
int MSTScene::findSet(int x) {
    if (parent[x] != x) parent[x] = findSet(parent[x]);
    return parent[x];
}

void MSTScene::unionSets(int a, int b) {
    a = findSet(a); b = findSet(b);
    if (a == b) return;
    if (rankUF[a] < rankUF[b]) std::swap(a, b);
    parent[b] = a;
    if (rankUF[a] == rankUF[b]) rankUF[a]++;
}

void MSTScene::runKruskal() {
    animating = true;
    logMessages.clear();
    totalCost = 0.f;
    logMessages.push_back("Kruskal's Algorithm");
    logMessages.push_back("Sort edges by weight...");

    // Collect unique edges (one direction only)
    std::vector<int> edgeIndices;
    for (int i = 0; i < (int)edges.size(); i += 2) {
        edgeIndices.push_back(i);
    }

    // Sort by weight
    std::sort(edgeIndices.begin(), edgeIndices.end(), [this](int a, int b) {
        return edges[a].weight < edges[b].weight;
    });

    // Initialize Union-Find
    parent.resize(nodes.size());
    rankUF.resize(nodes.size(), 0);
    std::iota(parent.begin(), parent.end(), 0);

    int edgesAdded = 0;
    for (int idx : edgeIndices) {
        auto& e = edges[idx];
        animQueue.push({MSTStep::CONSIDER_EDGE, idx,
            "Consider edge " + std::to_string(e.from) + "-" + std::to_string(e.to) +
            " (w=" + std::to_string((int)e.weight) + ")"});

        if (findSet(e.from) != findSet(e.to)) {
            unionSets(e.from, e.to);
            totalCost += e.weight;
            edgesAdded++;
            animQueue.push({MSTStep::ACCEPT_EDGE, idx,
                "Accept edge (no cycle). Total: " + std::to_string((int)totalCost)});
            if (edgesAdded == (int)nodes.size() - 1) break;
        } else {
            animQueue.push({MSTStep::REJECT_EDGE, idx,
                "Reject edge (would form cycle)"});
        }
    }
    animQueue.push({MSTStep::DONE, -1,
        "MST Complete! Total cost: " + std::to_string((int)totalCost)});
}

void MSTScene::runPrim() {
    animating = true;
    logMessages.clear();
    totalCost = 0.f;
    int start = 0;
    logMessages.push_back("Prim's Algorithm from node " + std::to_string(start));

    std::vector<bool> inMST(nodes.size(), false);
    // Priority queue: (weight, edgeIndex, toNode)
    using PQEntry = std::tuple<float, int, int>;
    std::priority_queue<PQEntry, std::vector<PQEntry>, std::greater<PQEntry>> pq;

    inMST[start] = true;
    nodes[start].color = Colors::NodeVisited;

    // Add edges from start
    for (int i = 0; i < (int)edges.size(); i++) {
        if (edges[i].from == start) {
            pq.push({edges[i].weight, i, edges[i].to});
        }
    }

    while (!pq.empty()) {
        auto [w, eidx, to] = pq.top();
        pq.pop();

        animQueue.push({MSTStep::CONSIDER_EDGE, eidx,
            "Consider edge to node " + std::to_string(to) + " (w=" + std::to_string((int)w) + ")"});

        if (inMST[to]) {
            animQueue.push({MSTStep::REJECT_EDGE, eidx, "Node already in MST"});
            continue;
        }

        inMST[to] = true;
        totalCost += w;
        animQueue.push({MSTStep::ACCEPT_EDGE, eidx,
            "Accept edge. Total: " + std::to_string((int)totalCost)});

        // Add new edges
        for (int i = 0; i < (int)edges.size(); i++) {
            if (edges[i].from == to && !inMST[edges[i].to]) {
                pq.push({edges[i].weight, i, edges[i].to});
            }
        }
    }
    animQueue.push({MSTStep::DONE, -1,
        "MST Complete! Total cost: " + std::to_string((int)totalCost)});
}

void MSTScene::loadSampleGraph() {
    nodes.clear(); edges.clear(); nextId = 0;
    logMessages.clear(); totalCost = 0.f;

    // Create 7 nodes in a nice layout
    float cx = SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f;
    float cy = WIN_H / 2.f;
    float r = 200.f;
    int n = 7;
    for (int i = 0; i < n; i++) {
        float angle = (float)i / n * 2.f * 3.14159f - 3.14159f / 2.f;
        nodes.push_back({nextId++, {cx + r * std::cos(angle), cy + r * std::sin(angle)}, Colors::NodeDefault});
    }

    // Add weighted edges
    auto addE = [this](int a, int b, float w) {
        edges.push_back({a, b, w, Colors::EdgeDefault});
        edges.push_back({b, a, w, Colors::EdgeDefault});
    };
    addE(0, 1, 7); addE(0, 3, 5); addE(1, 2, 8); addE(1, 3, 9);
    addE(1, 4, 7); addE(2, 4, 5); addE(3, 4, 15); addE(3, 5, 6);
    addE(4, 5, 8); addE(4, 6, 9); addE(5, 6, 11);

    statusBar.show("Sample graph loaded (7 nodes, 11 edges)", Colors::Green);
}

void MSTScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    backBtn.handleEvent(e, window);
    kruskalBtn.handleEvent(e, window);
    primBtn.handleEvent(e, window);
    resetBtn.handleEvent(e, window);
    clearBtn.handleEvent(e, window);
    addEdgeBtn.handleEvent(e, window);
    sampleBtn.handleEvent(e, window);
    fromInput.handleEvent(e, window);
    toInput.handleEvent(e, window);
    weightInput.handleEvent(e, window);

    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    if (m.x > SIDEBAR_W) {
        if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left) {
            int clicked = findNodeAt(m);
            if (clicked >= 0) {
                draggingNode = clicked;
            } else {
                // Create new node
                nodes.push_back({nextId++, m, Colors::NodeDefault});
                statusBar.show("Created node " + std::to_string(nextId - 1), Colors::Green);
            }
        }
        if (e.type == sf::Event::MouseButtonReleased) draggingNode = -1;
        if (e.type == sf::Event::MouseMoved && draggingNode >= 0) {
            nodes[draggingNode].pos = m;
        }
    }
}

void MSTScene::update(float dt) {
    statusBar.update(dt);

    if (animating && !animQueue.empty()) {
        stepTimer += dt;
        if (stepTimer >= stepDelay) {
            stepTimer = 0.f;
            MSTStep step = animQueue.front();
            animQueue.pop();

            switch (step.type) {
                case MSTStep::CONSIDER_EDGE:
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::Yellow;
                        edges[step.edgeIdx].considered = true;
                        // Also color reverse edge
                        if (step.edgeIdx + 1 < (int)edges.size()) {
                            edges[step.edgeIdx + 1].color = Colors::Yellow;
                            edges[step.edgeIdx + 1].considered = true;
                        }
                    }
                    break;
                case MSTStep::ACCEPT_EDGE:
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::EdgeMST;
                        edges[step.edgeIdx].inMST = true;
                        if (step.edgeIdx + 1 < (int)edges.size()) {
                            edges[step.edgeIdx + 1].color = Colors::EdgeMST;
                            edges[step.edgeIdx + 1].inMST = true;
                        }
                        // Color connected nodes
                        nodes[edges[step.edgeIdx].from].color = Colors::NodeVisited;
                        nodes[edges[step.edgeIdx].to].color = Colors::NodeVisited;
                    }
                    break;
                case MSTStep::REJECT_EDGE:
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::Red;
                        if (step.edgeIdx + 1 < (int)edges.size())
                            edges[step.edgeIdx + 1].color = Colors::Red;
                    }
                    break;
                case MSTStep::DONE:
                    animating = false;
                    statusBar.show("MST Complete! Cost: " + std::to_string((int)totalCost), Colors::Green);
                    break;
            }
            if (!step.message.empty()) logMessages.push_back(step.message);
        }
    }
}

void MSTScene::render(sf::RenderWindow& window) {
    window.clear(Colors::BgDark);

    // Sidebar
    sf::RectangleShape sidebar({SIDEBAR_W, (float)WIN_H});
    sidebar.setFillColor(Colors::BgPanel);
    window.draw(sidebar);

    sf::Text title;
    title.setFont(font);
    title.setString("Minimum Spanning Tree");
    title.setCharacterSize(18);
    title.setFillColor(Colors::Orange);
    title.setStyle(sf::Text::Bold);
    title.setPosition(95.f, 20.f);
    window.draw(title);

    backBtn.render(window);

    sf::Text edgeLbl;
    edgeLbl.setFont(font);
    edgeLbl.setString("Add Edge (from, to, weight):");
    edgeLbl.setCharacterSize(10);
    edgeLbl.setFillColor(Colors::TextSecondary);
    edgeLbl.setPosition(15.f, 58.f);
    window.draw(edgeLbl);

    fromInput.render(window);
    toInput.render(window);
    weightInput.render(window);
    addEdgeBtn.render(window);
    sampleBtn.render(window);
    kruskalBtn.render(window);
    primBtn.render(window);
    resetBtn.render(window);
    clearBtn.render(window);

    // Info panel
    infoPanel.clear();
    infoPanel.addLine("Nodes: " + std::to_string(nodes.size()) + "  Edges: " + std::to_string(edges.size() / 2), Colors::Cyan);
    if (totalCost > 0.f)
        infoPanel.addLine("MST Cost: " + std::to_string((int)totalCost), Colors::Green);
    infoPanel.addLine("", Colors::TextDim);
    infoPanel.addLine("Log:", Colors::Accent);
    for (size_t i = logMessages.size(); i > 0 && i > logMessages.size() - 10; i--) {
        sf::Color c = Colors::TextSecondary;
        if (logMessages[i-1].find("Accept") != std::string::npos) c = Colors::Green;
        if (logMessages[i-1].find("Reject") != std::string::npos) c = Colors::Red;
        if (logMessages[i-1].find("Consider") != std::string::npos) c = Colors::Yellow;
        if (logMessages[i-1].find("Complete") != std::string::npos) c = Colors::Green;
        infoPanel.addLine(logMessages[i-1], c);
    }
    infoPanel.render(window);

    // Draw edges
    for (size_t i = 0; i < edges.size(); i += 2) {
        auto& e = edges[i];
        if (e.from < (int)nodes.size() && e.to < (int)nodes.size()) {
            float thick = e.inMST ? 4.f : (e.considered ? 3.f : 2.f);
            drawLine(window, nodes[e.from].pos, nodes[e.to].pos, e.color, thick);
            drawEdgeWeight(window, nodes[e.from].pos, nodes[e.to].pos, e.weight, font, e.color);
        }
    }

    // Draw nodes
    for (auto& n : nodes) {
        drawNode(window, n.pos, std::to_string(n.id), n.color,
                 n.color == Colors::NodeVisited ? Colors::Green : Colors::Accent, font);
    }

    // Instructions
    sf::Text hint;
    hint.setFont(font);
    hint.setString("Click: add node | Drag: move | Use inputs to add weighted edges");
    hint.setCharacterSize(11);
    hint.setFillColor(Colors::TextDim);
    hint.setPosition(SIDEBAR_W + 10.f, WIN_H - 25.f);
    window.draw(hint);

    statusBar.render(window);
}
