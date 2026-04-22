<p align="center">
  <img src="preview.png" alt="Algorithm Visualizer Preview" width="700"/>
</p>

<h1 align="center">🧠 Algorithm Visualizer</h1>

<p align="center">
  <b>An interactive desktop application for visualizing classic data structure and graph algorithms.</b>
  <br/>
  Built with <b>C++17</b> and <b>SFML 2.6</b> — no external installs required.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue?logo=cplusplus&logoColor=white" alt="C++17"/>
  <img src="https://img.shields.io/badge/SFML-2.6.1-green?logo=sfml&logoColor=white" alt="SFML 2.6.1"/>
  <img src="https://img.shields.io/badge/CMake-3.16+-orange?logo=cmake&logoColor=white" alt="CMake"/>
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey?logo=windows&logoColor=white" alt="Windows"/>
  <img src="https://img.shields.io/badge/License-MIT-purple" alt="MIT License"/>
</p>

---

## ✨ Features

| Algorithm | Description |
|---|---|
| **AVL Tree** | Insert & delete nodes with animated LL / RR / LR / RL rotations and balance-factor display |
| **Min / Max Heap** | Toggle between min-heap and max-heap; animated heapify-up and heapify-down swaps |
| **Graph Traversal (BFS & DFS)** | Build a graph interactively, then watch Breadth-First and Depth-First Search step by step |
| **Minimum Spanning Tree** | Run **Kruskal's** or **Prim's** algorithm with edge-consideration animation |
| **Dijkstra's Shortest Path** | Visualize edge relaxation and shortest-path-tree construction from a source node |

### 🎨 UI Highlights

- **Premium dark theme** with a curated color palette (deep navy, glowing accents)
- **Smooth animations** — node movements, color transitions, and glow effects
- **Interactive graph building** — click to add nodes, drag to reposition, type to add edges
- **Responsive layout** — scales to any window size without black bars
- **Sidebar controls** — clean input fields, action buttons, info panels, and status bars
- **Keyboard shortcut** — press `Esc` to return to the main menu from any scene

---

## 📁 Project Structure

```
algo_visualizer/
├── CMakeLists.txt          # Build configuration (auto-downloads SFML)
├── build.bat               # One-click build script for Windows
├── AlgoVisualizer.exe      # Compiled executable (after build)
├── preview.png             # App preview image
├── README.md
└── src/
    ├── main.cpp            # Entry point, window & scene management
    ├── Common.h            # Constants, color palette, utility functions, Scene interface
    ├── UIElements.h/.cpp   # Reusable UI components (Button, TextInput, InfoPanel, StatusBar)
    ├── MenuScene.h/.cpp    # Main menu with card-style algorithm selection
    ├── AVLScene.h/.cpp     # AVL Tree visualization
    ├── HeapScene.h/.cpp    # Min/Max Heap visualization
    ├── GraphScene.h/.cpp   # BFS & DFS graph traversal
    ├── MSTScene.h/.cpp     # Kruskal's & Prim's MST algorithms
    └── DijkstraScene.h/.cpp# Dijkstra's shortest path algorithm
```

---

## 🛠️ Prerequisites

| Tool | Version | Notes |
|---|---|---|
| **CMake** | ≥ 3.16 | [Download](https://cmake.org/download/) |
| **MinGW-w64** (g++) | Any recent | Must support C++17. [Download (MSYS2)](https://www.msys2.org/) |

> **Note:** SFML 2.6.1 is downloaded and built automatically by CMake via `FetchContent` — you don't need to install it manually.

---

## 🚀 Build & Run

### Option 1 — One-Click Build (Windows)

```bash
# Double-click or run from terminal:
build.bat
```

This will configure, build, and auto-launch `AlgoVisualizer.exe`.

### Option 2 — Manual CMake Build

```bash
# Create build directory
mkdir build && cd build

# Configure (MinGW)
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build . --config Release -j4

# Run (executable is placed in the project root)
cd ..
.\AlgoVisualizer.exe
```

### Option 3 — Visual Studio (MSVC)

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
cd ..
.\AlgoVisualizer.exe
```

---

## 🎮 How to Use

1. **Launch** — Run `AlgoVisualizer.exe`. The main menu displays five algorithm cards.
2. **Select** — Click any card to enter that algorithm's visualization scene.
3. **Interact** — Use the sidebar to:
   - Type values into input fields
   - Click action buttons (Insert, Delete, Run BFS, etc.)
   - Read the info panel and status bar for real-time feedback
4. **Graph scenes** — Click on the canvas to add nodes; drag nodes to reposition them.
5. **Navigate** — Press `Esc` or click the **← Back** button to return to the menu.

---

## 🤝 Contributing

Contributions are welcome! Feel free to:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

## 🙏 Acknowledgements

- [SFML](https://www.sfml-dev.org/) — Simple and Fast Multimedia Library
- [CMake](https://cmake.org/) — Cross-platform build system
- Algorithms inspired by classic computer science textbooks

---

<p align="center">
  Made with ❤️ in C++
</p>
