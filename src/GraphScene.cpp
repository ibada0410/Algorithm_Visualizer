#include "GraphScene.h"

GraphScene::GraphScene(sf::Font& f, std::function<void()> back)
    : font(f), goBack(back)
{
    float sx = 15.f, sy = 70.f;
    backBtn = Button(font, "< Back", {sx, 15.f}, {80.f, 36.f}, Colors::BgCard, Colors::Accent);
    backBtn.onClick = [this]() { goBack(); };

    // Edge creation inputs
    float halfW = (SIDEBAR_W - 30.f - 10.f) / 2.f;
    sf::Text edgeLbl;
    fromInput = TextInput(font, "From", {sx, sy}, {50.f, 30.f});
    toInput = TextInput(font, "To", {sx + 55.f, sy}, {50.f, 30.f});
    addEdgeBtn = Button(font, "Add Edge", {sx + 110.f, sy}, {SIDEBAR_W - 30.f - 110.f, 30.f}, Colors::BgCard, Colors::Cyan);
    addEdgeBtn.onClick = [this]() {
        int f = fromInput.getInt(-1);
        int t = toInput.getInt(-1);
        if (f < 0 || f >= (int)nodes.size() || t < 0 || t >= (int)nodes.size() || f == t) {
            statusBar.show("Invalid node IDs", Colors::Red);
            return;
        }
        if (hasEdge(f, t)) {
            statusBar.show("Edge already exists", Colors::Orange);
            return;
        }
        edges.push_back({f, t, 1.f, Colors::EdgeDefault});
        edges.push_back({t, f, 1.f, Colors::EdgeDefault}); // Undirected
        statusBar.show("Added edge " + std::to_string(f) + " - " + std::to_string(t), Colors::Green);
        fromInput.clear();
        toInput.clear();
    };
    sy += 44.f;

    bfsBtn = Button(font, "Run BFS", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Green);
    bfsBtn.onClick = [this]() {
        if (traversing || nodes.empty()) return;
        int start = (selectedStart >= 0 && selectedStart < (int)nodes.size()) ? selectedStart : 0;
        resetStates();
        runBFS(start);
        statusBar.show("Running BFS from node " + std::to_string(start), Colors::Green);
    };

    dfsBtn = Button(font, "Run DFS", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Purple);
    dfsBtn.onClick = [this]() {
        if (traversing || nodes.empty()) return;
        int start = (selectedStart >= 0 && selectedStart < (int)nodes.size()) ? selectedStart : 0;
        resetStates();
        runDFS(start);
        statusBar.show("Running DFS from node " + std::to_string(start), Colors::Purple);
    };
    sy += 44.f;

    resetBtn = Button(font, "Reset", {sx, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Orange);
    resetBtn.onClick = [this]() {
        resetStates();
        while (!traversalQueue.empty()) traversalQueue.pop();
        traversing = false;
        traversalOrder.clear();
        logMessages.clear();
        statusBar.show("States reset", Colors::Orange);
    };

    clearBtn = Button(font, "Clear All", {sx + halfW + 10.f, sy}, {halfW, 34.f}, Colors::BgCard, Colors::Red);
    clearBtn.onClick = [this]() {
        nodes.clear();
        edges.clear();
        nextId = 0;
        selectedStart = -1;
        traversalOrder.clear();
        logMessages.clear();
        while (!traversalQueue.empty()) traversalQueue.pop();
        traversing = false;
        statusBar.show("Graph cleared", Colors::Red);
    };

    sy += 54.f;
    infoPanel = InfoPanel(font, {sx, sy}, SIDEBAR_W - 30.f);
    statusBar = StatusBar(font);
}

int GraphScene::findNodeAt(sf::Vector2f pos) {
    for (int i = (int)nodes.size() - 1; i >= 0; i--) {
        if (dist(pos, nodes[i].pos) < NODE_RADIUS + 5.f) return i;
    }
    return -1;
}

bool GraphScene::hasEdge(int from, int to) {
    for (auto& e : edges) {
        if (e.from == from && e.to == to) return true;
    }
    return false;
}

void GraphScene::resetStates() {
    for (auto& n : nodes) {
        n.state = GNode::UNVISITED;
        n.color = Colors::NodeDefault;
    }
    for (auto& e : edges) {
        e.color = Colors::EdgeDefault;
        e.highlighted = false;
    }
}

void GraphScene::runBFS(int startNode) {
    traversing = true;
    traversalOrder.clear();
    logMessages.clear();
    logMessages.push_back("BFS starting from node " + std::to_string(startNode));

    std::vector<bool> visited(nodes.size(), false);
    std::queue<int> q;
    q.push(startNode);
    visited[startNode] = true;

    traversalQueue.push({TraversalStep::QUEUE, startNode, -1, "Enqueue node " + std::to_string(startNode)});

    while (!q.empty()) {
        int curr = q.front(); q.pop();
        traversalQueue.push({TraversalStep::VISIT, curr, -1, "Visit node " + std::to_string(curr)});

        for (size_t i = 0; i < edges.size(); i++) {
            if (edges[i].from == curr && !visited[edges[i].to]) {
                visited[edges[i].to] = true;
                q.push(edges[i].to);
                traversalQueue.push({TraversalStep::EDGE_HIGHLIGHT, -1, (int)i, ""});
                traversalQueue.push({TraversalStep::QUEUE, edges[i].to, -1, "Enqueue node " + std::to_string(edges[i].to)});
            }
        }
    }
    traversalQueue.push({TraversalStep::DONE, -1, -1, "BFS Complete!"});
}

void GraphScene::runDFS(int startNode) {
    traversing = true;
    traversalOrder.clear();
    logMessages.clear();
    logMessages.push_back("DFS starting from node " + std::to_string(startNode));

    std::vector<bool> visited(nodes.size(), false);
    std::stack<int> stk;
    stk.push(startNode);

    traversalQueue.push({TraversalStep::QUEUE, startNode, -1, "Push node " + std::to_string(startNode)});

    while (!stk.empty()) {
        int curr = stk.top(); stk.pop();
        if (visited[curr]) continue;
        visited[curr] = true;

        traversalQueue.push({TraversalStep::VISIT, curr, -1, "Visit node " + std::to_string(curr)});

        // Push neighbors in reverse order for proper DFS order
        std::vector<int> neighbors;
        for (size_t i = 0; i < edges.size(); i++) {
            if (edges[i].from == curr && !visited[edges[i].to]) {
                neighbors.push_back((int)i);
            }
        }
        for (int i = (int)neighbors.size() - 1; i >= 0; i--) {
            int ei = neighbors[i];
            traversalQueue.push({TraversalStep::EDGE_HIGHLIGHT, -1, ei, ""});
            traversalQueue.push({TraversalStep::QUEUE, edges[ei].to, -1, "Push node " + std::to_string(edges[ei].to)});
            stk.push(edges[ei].to);
        }
    }
    traversalQueue.push({TraversalStep::DONE, -1, -1, "DFS Complete!"});
}

void GraphScene::handleEvent(const sf::Event& e, sf::RenderWindow& window) {
    backBtn.handleEvent(e, window);
    bfsBtn.handleEvent(e, window);
    dfsBtn.handleEvent(e, window);
    resetBtn.handleEvent(e, window);
    clearBtn.handleEvent(e, window);
    addEdgeBtn.handleEvent(e, window);
    fromInput.handleEvent(e, window);
    toInput.handleEvent(e, window);

    sf::Vector2f m = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    // Only handle graph interaction in the main area
    if (m.x > SIDEBAR_W) {
        if (e.type == sf::Event::MouseButtonPressed) {
            if (e.mouseButton.button == sf::Mouse::Left) {
                int clicked = findNodeAt(m);
                if (clicked >= 0) {
                    // Select start node or start dragging
                    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
                        // Create edge
                        if (edgeFrom < 0) {
                            edgeFrom = clicked;
                            statusBar.show("Click another node to create edge", Colors::Cyan);
                        } else {
                            if (edgeFrom != clicked && !hasEdge(edgeFrom, clicked)) {
                                edges.push_back({edgeFrom, clicked, 1.f, Colors::EdgeDefault});
                                edges.push_back({clicked, edgeFrom, 1.f, Colors::EdgeDefault});
                                statusBar.show("Edge created: " + std::to_string(edgeFrom) + " - " + std::to_string(clicked), Colors::Green);
                            }
                            edgeFrom = -1;
                        }
                    } else {
                        selectedStart = clicked;
                        draggingNode = clicked;
                        statusBar.show("Selected node " + std::to_string(clicked) + " as start", Colors::Cyan);
                    }
                } else {
                    // Create new node
                    GNode node;
                    node.id = nextId++;
                    node.pos = m;
                    node.color = Colors::NodeDefault;
                    node.label = std::to_string(node.id);
                    nodes.push_back(node);
                    statusBar.show("Created node " + std::to_string(node.id), Colors::Green);
                    edgeFrom = -1;
                }
            }
            if (e.mouseButton.button == sf::Mouse::Right) {
                int clicked = findNodeAt(m);
                if (clicked >= 0) {
                    selectedStart = clicked;
                    statusBar.show("Start node set to " + std::to_string(clicked), Colors::Accent);
                }
            }
        }
        if (e.type == sf::Event::MouseButtonReleased) {
            draggingNode = -1;
        }
        if (e.type == sf::Event::MouseMoved && draggingNode >= 0) {
            nodes[draggingNode].pos = m;
        }
    }
}

void GraphScene::update(float dt) {
    statusBar.update(dt);

    // Animate traversal
    if (traversing && !traversalQueue.empty()) {
        stepTimer += dt;
        if (stepTimer >= stepDelay) {
            stepTimer = 0.f;
            TraversalStep step = traversalQueue.front();
            traversalQueue.pop();

            switch (step.type) {
                case TraversalStep::VISIT:
                    if (step.nodeId >= 0 && step.nodeId < (int)nodes.size()) {
                        nodes[step.nodeId].state = GNode::VISITED;
                        nodes[step.nodeId].color = Colors::NodeVisited;
                        traversalOrder.push_back(step.nodeId);
                    }
                    if (!step.message.empty()) logMessages.push_back(step.message);
                    break;
                case TraversalStep::QUEUE:
                    if (step.nodeId >= 0 && step.nodeId < (int)nodes.size() &&
                        nodes[step.nodeId].state == GNode::UNVISITED) {
                        nodes[step.nodeId].state = GNode::QUEUED;
                        nodes[step.nodeId].color = Colors::NodeActive;
                    }
                    if (!step.message.empty()) logMessages.push_back(step.message);
                    break;
                case TraversalStep::EDGE_HIGHLIGHT:
                    if (step.edgeIdx >= 0 && step.edgeIdx < (int)edges.size()) {
                        edges[step.edgeIdx].color = Colors::EdgeHighlight;
                        edges[step.edgeIdx].highlighted = true;
                    }
                    break;
                case TraversalStep::DONE:
                    traversing = false;
                    if (!step.message.empty()) logMessages.push_back(step.message);
                    statusBar.show("Traversal complete!", Colors::Green);
                    break;
            }
        }
    }
}

void GraphScene::render(sf::RenderWindow& window) {
    window.clear(Colors::BgDark);

    // Sidebar
    sf::RectangleShape sidebar({SIDEBAR_W, (float)WIN_H});
    sidebar.setFillColor(Colors::BgPanel);
    window.draw(sidebar);

    sf::Text title;
    title.setFont(font);
    title.setString("Graph Traversal");
    title.setCharacterSize(22);
    title.setFillColor(Colors::Green);
    title.setStyle(sf::Text::Bold);
    title.setPosition(110.f, 18.f);
    window.draw(title);

    backBtn.render(window);

    // Edge input
    sf::Text edgeLbl;
    edgeLbl.setFont(font);
    edgeLbl.setString("Add Edge:");
    edgeLbl.setCharacterSize(11);
    edgeLbl.setFillColor(Colors::TextSecondary);
    edgeLbl.setPosition(15.f, 58.f);
    window.draw(edgeLbl);

    fromInput.render(window);
    toInput.render(window);
    addEdgeBtn.render(window);
    bfsBtn.render(window);
    dfsBtn.render(window);
    resetBtn.render(window);
    clearBtn.render(window);

    // Info panel
    infoPanel.clear();
    infoPanel.addLine("Nodes: " + std::to_string(nodes.size()) + "  Edges: " + std::to_string(edges.size() / 2), Colors::Cyan);
    if (selectedStart >= 0)
        infoPanel.addLine("Start: node " + std::to_string(selectedStart), Colors::Accent);

    if (!traversalOrder.empty()) {
        std::string order;
        for (size_t i = 0; i < traversalOrder.size(); i++) {
            if (i > 0) order += " -> ";
            order += std::to_string(traversalOrder[i]);
        }
        infoPanel.addLine("Order: " + order, Colors::Green);
    }

    infoPanel.addLine("", Colors::TextDim);
    infoPanel.addLine("Log:", Colors::Accent);
    for (size_t i = logMessages.size(); i > 0 && i > logMessages.size() - 8; i--) {
        sf::Color c = Colors::TextSecondary;
        if (logMessages[i-1].find("Visit") != std::string::npos) c = Colors::Green;
        if (logMessages[i-1].find("Enqueue") != std::string::npos || logMessages[i-1].find("Push") != std::string::npos) c = Colors::Orange;
        if (logMessages[i-1].find("Complete") != std::string::npos) c = Colors::Yellow;
        infoPanel.addLine(logMessages[i-1], c);
    }
    infoPanel.render(window);

    // Instructions
    sf::Text hint;
    hint.setFont(font);
    hint.setString("Click: add node | Drag: move | Shift+Click: edge | RClick: set start");
    hint.setCharacterSize(11);
    hint.setFillColor(Colors::TextDim);
    hint.setPosition(SIDEBAR_W + 10.f, WIN_H - 25.f);
    window.draw(hint);

    // Draw edges
    for (size_t i = 0; i < edges.size(); i += 2) { // Draw only one direction
        if (i >= edges.size()) break;
        auto& e = edges[i];
        if (e.from < (int)nodes.size() && e.to < (int)nodes.size()) {
            sf::Color col = e.highlighted ? Colors::EdgeHighlight : Colors::EdgeDefault;
            float thick = e.highlighted ? 3.f : 2.f;
            drawLine(window, nodes[e.from].pos, nodes[e.to].pos, col, thick);
        }
    }

    // Draw nodes
    for (auto& n : nodes) {
        sf::Color fill = n.color;
        sf::Color outline = Colors::Accent;

        if (n.id == selectedStart) outline = Colors::Yellow;

        drawNode(window, n.pos, n.label, fill, outline, font);
    }

    statusBar.render(window);
}
