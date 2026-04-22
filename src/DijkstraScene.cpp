#include "DijkstraScene.h"

DijkstraScene::DijkstraScene(sf::Font& f, std::function<void()> back)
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
        if (f < 0 || f >= (int)nodes.size() || t < 0 || t >= (int)nodes.size() || f == t || w < 0) {
            statusBar.show("Invalid input", Colors::Red);
            return;
        }
        if (hasEdge(f, t)) { statusBar.show("Edge exists", Colors::Orange); return; }
        edges.push_back({f, t, w, Colors::EdgeDefault, false, false});
        edges.push_back({t, f, w, Colors::EdgeDefault, false, false});
        statusBar.show("Edge " + std::to_string(f) + "-" + std::to_string(t) + " w=" + std::to_string((int)w), Colors::Green);
        fromInput.clear(); toInput.clear(); weightInput.clear();
    };
    sy += 34.f;

    sampleBtn = Button(font, "Load Sample Graph", {sx, sy}, {SIDEBAR_W - 30.f, 30.f}, Colors::BgCard, Colors::Accent);
    sampleBtn.onClick = [this]() { loadSampleGraph(); };
    sy += 40.f;

    runBtn = Button(font, "Run Dijkstra", {sx, sy}, {SIDEBAR_W - 30.f, 34.f}, Colors::BgCard, Colors::Purple);
    runBtn.onClick = [this]() {
        if (animating || nodes.size() < 2) return;
        resetStates();
        runDijkstra();
    };
    sy += 44.f;

    resetBtn = Button(font, "Reset", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Orange);
    resetBtn.onClick = [this]() {
        resetStates();
        while (!animQueue.empty()) animQueue.pop();
        animating = false;
        logMessages.clear();
    };

    clearBtn = Button(font, "Clear All", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Red);
    clearBtn.onClick = [this]() {
        nodes.clear(); edges.clear(); nextId = 0;
        logMessages.clear();
        while (!animQueue.empty()) animQueue.pop();
        animating = false; sourceNode = 0;
    };

    sy += 54.f;
    infoPanel = InfoPanel(font, {sx, sy}, SIDEBAR_W - 30.f);
    statusBar = StatusBar(font);
}

int DijkstraScene::findNodeAt(sf::Vector2f pos) {
    for (int i = (int)nodes.size() - 1; i >= 0; i--) {
        if (dist(pos, nodes[i].pos) < NODE_RADIUS + 5.f) return i;
    }
    return -1;
}

bool DijkstraScene::hasEdge(int from, int to) {
    for (auto& e : edges) {
        if (e.from == from && e.to == to) return true;
    }
    return false;
}

void DijkstraScene::resetStates() {
    for (auto& n : nodes) {
        n.color = Colors::NodeDefault;
        n.dist = 1e9f;
        n.prev = -1;
        n.finalized = false;
    }
    for (auto& e : edges) {
        e.color = Colors::EdgeDefault;
        e.inSPT = false;
        e.relaxed = false;
    }
}

void DijkstraScene::runDijkstra() {
    animating = true;
    logMessages.clear();
    logMessages.push_back("Dijkstra from node " + std::to_string(sourceNode));

    int n = (int)nodes.size();
    std::vector<float> d(n, 1e9f);
    std::vector<int> prev(n, -1);
    std::vector<bool> finalized(n, false);
    d[sourceNode] = 0.f;

    animQueue.push({DijkStep::UPDATE_DIST, sourceNode, -1, 0.f,
        "Set dist[" + std::to_string(sourceNode) + "] = 0"});

    for (int iter = 0; iter < n; iter++) {
        // Find unfinalized node with minimum distance
        int u = -1;
        float minD = 1e9f;
        for (int i = 0; i < n; i++) {
            if (!finalized[i] && d[i] < minD) {
                minD = d[i];
                u = i;
            }
        }
        if (u < 0) break;

        finalized[u] = true;
        animQueue.push({DijkStep::SELECT_NODE, u, -1, d[u],
            "Select node " + std::to_string(u) + " (dist=" + std::to_string((int)d[u]) + ")"});
        animQueue.push({DijkStep::FINALIZE, u, -1, d[u], ""});

        // Relax edges
        for (int i = 0; i < (int)edges.size(); i++) {
            if (edges[i].from == u && !finalized[edges[i].to]) {
                int v = edges[i].to;
                float w = edges[i].weight;
                float newDist = d[u] + w;

                animQueue.push({DijkStep::RELAX_EDGE, v, i, newDist,
                    "Relax " + std::to_string(u) + "->" + std::to_string(v) +
                    " : " + std::to_string((int)d[u]) + "+" + std::to_string((int)w) +
                    "=" + std::to_string((int)newDist) +
                    (newDist < d[v] ? " < " + std::to_string((int)d[v]) + " UPDATE" :
                                     " >= " + std::to_string((int)d[v]) + " skip")});

                if (newDist < d[v]) {
                    // Find and unmark old prev edge
                    d[v] = newDist;
                    prev[v] = u;
                    animQueue.push({DijkStep::UPDATE_DIST, v, i, newDist, ""});
                }
            }
        }
    }

    // Store final distances
    for (int i = 0; i < n; i++) {
        nodes[i].dist = d[i];
        nodes[i].prev = prev[i];
    }

    animQueue.push({DijkStep::DONE, -1, -1, 0.f, "Dijkstra complete!"});
}

void DijkstraScene::loadSampleGraph() {
    nodes.clear(); edges.clear(); nextId = 0;
    logMessages.clear(); sourceNode = 0;

    float cx = SIDEBAR_W + (WIN_W - SIDEBAR_W) / 2.f;
    float cy = WIN_H / 2.f;

    // Create 6 nodes
    std::vector<sf::Vector2f> positions = {
        {cx - 250.f, cy - 120.f}, {cx, cy - 180.f}, {cx + 250.f, cy - 120.f},
        {cx - 250.f, cy + 120.f}, {cx, cy + 180.f}, {cx + 250.f, cy + 120.f}
    };

    for (int i = 0; i < 6; i++) {
        nodes.push_back({nextId++, positions[i], Colors::NodeDefault, 1e9f, -1, false});
    }

    auto addE = [this](int a, int b, float w) {
        edges.push_back({a, b, w, Colors::EdgeDefault, false, false});
        edges.push_back({b, a, w, Colors::EdgeDefault, false, false});
    };
    addE(0, 1, 4); addE(0, 3, 2); addE(1, 2, 3); addE(1, 4, 3);
    addE(2, 5, 2); addE(3, 4, 6); addE(4, 5, 1);

    statusBar.show("Sample graph loaded (6 nodes, 7 edges)", Colors::Green);
}

void DijkstraScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    backBtn.handleEvent(e, window);
    runBtn.handleEvent(e, window);
    resetBtn.handleEvent(e, window);
    clearBtn.handleEvent(e, window);
    addEdgeBtn.handleEvent(e, window);
    sampleBtn.handleEvent(e, window);
    fromInput.handleEvent(e, window);
    toInput.handleEvent(e, window);
    weightInput.handleEvent(e, window);

    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    if (m.x > SIDEBAR_W) {
        if (e.type == sf::Event::MouseButtonPressed) {
            if (e.mouseButton.button == sf::Mouse::Left) {
                int clicked = findNodeAt(m);
                if (clicked >= 0) {
                    draggingNode = clicked;
                } else {
                    nodes.push_back({nextId++, m, Colors::NodeDefault, 1e9f, -1, false});
                    statusBar.show("Created node " + std::to_string(nextId - 1), Colors::Green);
                }
            }
            if (e.mouseButton.button == sf::Mouse::Right) {
                int clicked = findNodeAt(m);
                if (clicked >= 0) {
                    sourceNode = clicked;
                    statusBar.show("Source set to node " + std::to_string(clicked), Colors::Accent);
                }
            }
        }
        if (e.type == sf::Event::MouseButtonReleased) draggingNode = -1;
        if (e.type == sf::Event::MouseMoved && draggingNode >= 0) {
            nodes[draggingNode].pos = m;
        }
    }
}

void DijkstraScene::update(float dt) {
    statusBar.update(dt);

    if (animating && !animQueue.empty()) {
        stepTimer += dt;
        if (stepTimer >= stepDelay) {
            stepTimer = 0.f;
            DijkStep step = animQueue.front();
            animQueue.pop();

            switch (step.type) {
                case DijkStep::SELECT_NODE:
                    if (step.nodeId >= 0 && step.nodeId < (int)nodes.size())
                        nodes[step.nodeId].color = Colors::NodeActive;
                    break;
                case DijkStep::FINALIZE:
                    if (step.nodeId >= 0 && step.nodeId < (int)nodes.size()) {
                        nodes[step.nodeId].color = Colors::NodeVisited;
                        nodes[step.nodeId].finalized = true;
                        nodes[step.nodeId].dist = step.newDist;
                    }
                    break;
                case DijkStep::RELAX_EDGE:
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::Yellow;
                        edges[step.edgeIdx].relaxed = true;
                    }
                    break;
                case DijkStep::UPDATE_DIST:
                    if (step.nodeId >= 0 && step.nodeId < (int)nodes.size()) {
                        nodes[step.nodeId].dist = step.newDist;
                        nodes[step.nodeId].color = Colors::NodeActive;
                    }
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::EdgeHighlight;
                        edges[step.edgeIdx].inSPT = true;
                        // Remove old SPT edge to this node
                        for (auto& e : edges) {
                            if (e.to == step.nodeId && e.inSPT && &e != &edges[step.edgeIdx]) {
                                e.inSPT = false;
                                e.color = Colors::EdgeDefault;
                            }
                        }
                    }
                    break;
                case DijkStep::DONE:
                    animating = false;
                    // Highlight final SPT
                    for (auto& n : nodes) {
                        if (n.prev >= 0) {
                            for (auto& e : edges) {
                                if (e.from == n.prev && e.to == n.id) {
                                    e.color = Colors::Purple;
                                    e.inSPT = true;
                                }
                            }
                        }
                    }
                    statusBar.show("Dijkstra complete!", Colors::Green);
                    break;
            }
            if (!step.message.empty()) logMessages.push_back(step.message);
        }
    }
}

void DijkstraScene::render(sf::RenderWindow& window) {
    window.clear(Colors::BgDark);

    // Sidebar
    sf::RectangleShape sidebar({SIDEBAR_W, (float)WIN_H});
    sidebar.setFillColor(Colors::BgPanel);
    window.draw(sidebar);

    sf::Text title;
    title.setFont(font);
    title.setString("Dijkstra's Algorithm");
    title.setCharacterSize(20);
    title.setFillColor(Colors::Purple);
    title.setStyle(sf::Text::Bold);
    title.setPosition(100.f, 20.f);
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
    runBtn.render(window);
    resetBtn.render(window);
    clearBtn.render(window);

    // Info panel
    infoPanel.clear();
    infoPanel.addLine("Source: node " + std::to_string(sourceNode), Colors::Purple);
    infoPanel.addLine("Nodes: " + std::to_string(nodes.size()) + "  Edges: " + std::to_string(edges.size() / 2), Colors::Cyan);

    // Distance table
    infoPanel.addLine("", Colors::TextDim);
    infoPanel.addLine("Distances:", Colors::Accent);
    for (auto& n : nodes) {
        std::string d = n.dist >= 1e8f ? "INF" : std::to_string((int)n.dist);
        sf::Color c = n.finalized ? Colors::Green : Colors::TextSecondary;
        infoPanel.addLine("  Node " + std::to_string(n.id) + ": " + d, c);
    }

    infoPanel.addLine("", Colors::TextDim);
    infoPanel.addLine("Log:", Colors::Accent);
    for (size_t i = logMessages.size(); i > 0 && i > logMessages.size() - 6; i--) {
        sf::Color c = Colors::TextSecondary;
        if (logMessages[i-1].find("UPDATE") != std::string::npos) c = Colors::Green;
        if (logMessages[i-1].find("skip") != std::string::npos) c = Colors::TextDim;
        if (logMessages[i-1].find("Select") != std::string::npos) c = Colors::Orange;
        if (logMessages[i-1].find("complete") != std::string::npos) c = Colors::Green;
        infoPanel.addLine(logMessages[i-1], c);
    }
    infoPanel.render(window);

    // Draw edges
    for (size_t i = 0; i < edges.size(); i += 2) {
        auto& e = edges[i];
        if (e.from < (int)nodes.size() && e.to < (int)nodes.size()) {
            float thick = e.inSPT ? 4.f : (e.relaxed ? 3.f : 2.f);
            drawLine(window, nodes[e.from].pos, nodes[e.to].pos, e.color, thick);
            drawEdgeWeight(window, nodes[e.from].pos, nodes[e.to].pos, e.weight, font, e.color);
        }
    }

    // Draw nodes
    for (auto& n : nodes) {
        sf::Color fill = n.color;
        sf::Color outline = Colors::Accent;
        if (n.id == sourceNode) outline = Colors::Purple;
        if (n.finalized) outline = Colors::Green;

        drawNode(window, n.pos, std::to_string(n.id), fill, outline, font);

        // Distance label
        std::string dLabel = n.dist >= 1e8f ? "INF" : std::to_string((int)n.dist);
        sf::Text dText;
        dText.setFont(font);
        dText.setString("d=" + dLabel);
        dText.setCharacterSize(11);
        dText.setFillColor(n.finalized ? Colors::Green : Colors::Yellow);
        sf::FloatRect db = dText.getLocalBounds();
        dText.setOrigin(db.left + db.width / 2.f, db.top);
        dText.setPosition(n.pos.x, n.pos.y + NODE_RADIUS + 6.f);
        window.draw(dText);
    }

    // Instructions
    sf::Text hint;
    hint.setFont(font);
    hint.setString("Click: add node | Drag: move | RClick: set source | Add edges via inputs");
    hint.setCharacterSize(11);
    hint.setFillColor(Colors::TextDim);
    hint.setPosition(SIDEBAR_W + 10.f, WIN_H - 25.f);
    window.draw(hint);

    statusBar.render(window);
}
