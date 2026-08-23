# Visualization of Dijkstra Algorithm

A Qt Widgets desktop app that visualizes shortest-path delivery routing on a randomly weighted city grid, using Dijkstra's algorithm.

![Qt](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)
![C++](https://img.shields.io/badge/C++-17-00599C?logo=c%2B%2B&logoColor=white)

## Overview

The app generates a 5x10 grid of 50 city nodes (labeled `A`–`Z`, then `A'`–`X'`), connects adjacent nodes with randomly weighted edges, and renders the whole map in a `QGraphicsView`. Enter a start and end node, hit **Start Delivery**, and a delivery marker animates step-by-step along the shortest path found by Dijkstra's algorithm.

## Features

- Procedurally generated grid map with randomized edge weights
- Shortest-path routing via Dijkstra's algorithm
- Animated delivery marker that walks the computed path node-by-node
- Simple text-based node lookup (type a node name like `A` or `Z`)

## Requirements

- Qt 6 (Widgets module)
- A C++17-compatible compiler
- qmake (bundled with Qt) or Qt Creator

## Building

### Qt Creator
1. Open the `.pro` file in Qt Creator.
2. Select a Qt 6 kit.
3. Build and run (Ctrl+R).


## Usage

1. Launch the app.
2. Type a start node name (e.g. `A`) and an end node name (e.g. `Z`).
3. Click **Start Delivery**.
4. The red marker animates along the computed shortest path, one node per second.

## How It Works

- **`CityMap`** (`graph.h`) builds a grid graph where each node connects to its right and bottom neighbors, with random edge weights between 1 and 20.
- **`dijkstra(start, end)`** runs a standard priority-queue-based Dijkstra's algorithm and reconstructs the path via parent pointers.
- **`MainWindow`** draws the graph once at startup (nodes, edges, and weight labels) and reuses a `QTimer` to animate the delivery marker along the returned path.

## Known Limitations / Roadmap

- Edge weights are randomized on every app launch but are currently **not seeded**, so if you build without seeding `rand()`, the same layout may repeat across runs.
- Invalid node names currently need validation (typing a name that doesn't exist should be handled gracefully).
- `structures.h` defines `Restaurant` and `MenuItem` structs for a planned food-delivery layer (pick a restaurant instead of typing raw node names) — not yet wired into the UI.
