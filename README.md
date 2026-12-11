# Water Supply Management

**Max-flow analysis of Portugal's water supply network: how much water each city can get, which cities fall short, how to spread the load more evenly, and what breaks when a reservoir, pumping station or pipe goes offline.**

<p align="center">
  <img src="docs/media/hero.gif" width="800" alt="Edmonds-Karp filling the Portugal network path by path, then the balancing heuristic evening out pipe usage, then a reservoir being removed">
</p>

## About

A C++ command-line tool that models a national water network as a **flow network** and answers planning questions with graph algorithms. It loads reservoirs, pumping stations, cities and pipes from CSV files, then uses **Edmonds-Karp** to compute the maximum flow every city can receive.

- **Context:** Project 1 for *Desenho de Algoritmos* (Algorithm Design), L.EIC, FEUP, 2023/24 (March–April 2024)
- **Team:** group 3 of class 2LEIC04, three students ([credits](#credits))
- **Datasets:** mainland Portugal (24 reservoirs, 81 pumping stations, 22 cities, 173 pipes) and Madeira (4 / 12 / 10 / 41)

The original deliverable is the terminal program. The **interactive visualizer** shown above was added in 2026 for my portfolio: it ports the C++ algorithms to JavaScript line by line and checks them against the original program's output.

## Features

The terminal menu covers the project's three groups of requirements:

| Menu option | What it does |
| --- | --- |
| **1. Maximum amount of water** | Max flow to one city (by code or name) or to every city, plus the network-wide total. |
| **2. Cities that cannot be supplied** | Every city whose flow is below its demand, with the deficit in m³/s. |
| **3. Balanced distribution** | Runs the balancing heuristic and reports how the average, variance and maximum of *capacity − flow* over all pipes improved. |
| **4. List of affected cities** | For each pumping station, and for each pipe, which cities lose water if it goes out of service. |
| **5. Change network** | Removes reservoirs, stations or pipes (one or several), recomputes max flow and shows each affected city as *before → after*. The network is then restored. |

### Interactive visualizer

Open [`docs/visualizer/index.html`](docs/visualizer/index.html) in a browser, or serve it locally (`python3 -m http.server -d docs/visualizer` and go to http://localhost:8000). It needs no build step.

- **Max flow:** step through the 83 augmenting paths Edmonds-Karp finds on the Portugal network and watch the total climb to 24,163 m³/s. Pipe colours show usage, from idle (blue) to saturated (amber).
- **Balance:** replay the 6,907 rerouting moves of the balancing heuristic, with live statistics.
- **What if:** click any reservoir, station or pipe to take it offline. Max flow is recomputed and the affected cities are listed.
- Switch between the **Portugal** and **Madeira** datasets. Hover any element for details.

## Gallery

<table>
  <tr>
    <td><img src="docs/media/screenshots/01-max-flow.png" width="400" alt="Max flow on the Portugal network, hovering Porto"></td>
    <td><img src="docs/media/screenshots/02-balance.png" width="400" alt="Balancing statistics after the heuristic"></td>
    <td><img src="docs/media/screenshots/03-what-if.png" width="400" alt="What-if: reservoir R_1 and station PS_63 removed"></td>
  </tr>
  <tr>
    <td align="center">Max flow: 9 cities fall short. Porto is missing 674 m³/s</td>
    <td align="center">Balancing: spare-capacity variance from 3.52M to 3.05M</td>
    <td align="center">What if: R_1 and PS_63 offline, Lisboa and Porto affected</td>
  </tr>
  <tr>
    <td><img src="docs/media/screenshots/04-madeira.png" width="400" alt="Madeira dataset after balancing"></td>
    <td><img src="docs/media/screenshots/05-terminal.png" width="400" alt="The original C++ terminal program"></td>
    <td><img src="docs/media/screenshots/06-slides-class-diagram.png" width="400" alt="Class diagram slide from the project presentation"></td>
  </tr>
  <tr>
    <td align="center">Madeira: balancing cuts the variance by 61%</td>
    <td align="center">The original C++ program</td>
    <td align="center">Class diagram from our presentation</td>
  </tr>
</table>

A 30-second screen recording is in [`docs/media/clips/visualizer-demo.mp4`](docs/media/clips/visualizer-demo.mp4).

## Tech stack and technical highlights

**C++17**, CMake, the course's `Graph<T>` template, Doxygen comments. The visualizer is vanilla **JavaScript + SVG** with no dependencies.

<p align="center"><img src="docs/media/diagrams/flow-network-model.png" width="760" alt="Flow network model: super source, reservoirs, stations, cities, super sink"></p>

- **Super source and super sink.** A virtual source feeds every reservoir, with capacity equal to the reservoir's max delivery. Every city drains into a virtual sink, with capacity equal to its demand. A single Edmonds-Karp run, **O(V·E²)**, then gives the network-wide max flow and every city's share. A city whose edge to the sink is not saturated is short of water.
- **Bidirectional pipes** become two opposite edges with the same capacity. The BFS walks residual capacity forwards and existing flow backwards, so flow can be cancelled and rerouted.
- **Flow balancing heuristic (my favourite part).** Max flow says nothing about *how* the water is spread: Edmonds-Karp saturates some pipes and leaves others idle. Our heuristic works pipe by pipe. For a pipe `u→v` with flow `f`, it runs a BFS from `u` for a *longer* route to `v` whose pipes each have at least `f` spare capacity, using a cycle check so routes never loop back on themselves. If it finds one, it moves half the flow there. It repeats until a full pass changes nothing. Every city keeps exactly the same flow, but the load evens out. Variance of spare capacity drops **13%** on Portugal (3.52M → 3.05M) and **61%** on Madeira (53,449 → 20,616). Complexity is O(K·E·(V + E²)) for K improving passes.
- **Resilience analysis without rebuilding the graph.** Reservoirs and stations are disabled with a `removed` flag that the BFS respects. Pipes are deleted from the working graph and restored from an untouched `baseGraph`. After each change, max flow is recomputed and compared with the saved baseline.
- **A verified port for the visualizer.** `docs/visualizer/flow.js` copies the C++ exactly: the same insertion order, BFS order and integer truncations. `tools/verify.js` checks it against the original program's output, and every pipe's flow matches the C++ build after both Edmonds-Karp and balancing.

## Project structure

<p align="center"><img src="docs/media/diagrams/architecture.png" width="760" alt="Architecture: main → DisplayMenu → Menu → Graph / Data; web visualizer port"></p>

```
├── main.cpp                 # entry point
├── DisplayMenu.{h,cpp}      # terminal UI: menus, input, output
├── Menu.{h,cpp}             # algorithms: Edmonds-Karp, deficits, balancing, network changes
├── Data.{h,cpp}             # CSV loaders
├── City / Reservoir / Station.{h,cpp}
├── DataStructures/          # Graph.h (course template) and MutablePriorityQueue.h
├── Data/                    # Portugal and Madeira datasets (CSV + annotated map PDFs)
└── docs/
    ├── visualizer/          # interactive web visualizer (flow.js port, app.js UI, layouts, tools)
    ├── media/               # README and portfolio media
    └── slides.pdf           # project presentation (Portuguese)
```

## Build and run

### C++ program

You need a C++17 compiler: GCC, Clang or Apple Clang. CMake is optional.

```bash
# with CMake
cmake -S . -B build && cmake --build build

# or without CMake
mkdir -p build && c++ -std=c++17 -O2 *.cpp -o build/Projeto1
```

The program reads `Reservoir.csv`, `Stations.csv`, `Cities.csv` and `Pipes.csv` from the **current directory**, so run it from the dataset folder:

```bash
cd Data/Project1LargeDataSet && ../../build/Projeto1
```

Known limitations of the original code:
- The Madeira files use different names (`*_Madeira.csv`), and some populations are quoted (`"2,517"`). To load them, copy them under the names above and remove the thousands separators.
- Menu input is meant to be typed. Piping input that ends with EOF makes the menu loop forever.

Tested on macOS with Apple Clang 21. It originally targeted GCC/MinGW: three `map.find(x) != nullptr` checks only compiled there and were changed to `!= map.end()`.

### Visualizer

Open `docs/visualizer/index.html` directly in a browser, or serve the folder on localhost (`python3 -m http.server -d docs/visualizer`). To regenerate the data bundle or re-run the checks (Node.js required):

```bash
node docs/visualizer/tools/build-data.js   # Data/*.csv + layout/*.json -> datasets.js
node docs/visualizer/tools/verify.js       # compares flow.js with the C++ program's results
```

The node positions were traced from the annotated map PDFs that came with the datasets. The land outlines are simplified shapes taken from the same maps.

## Credits

| Member | Main contributions |
| --- | --- |
| **Alexandre Costa** (me) | Edmonds-Karp max flow with the super source and super sink; city demand limits; the **flow balancing heuristic** and its statistics; CSV parsing; first version of the menu; complexity analysis. 2026: the interactive visualizer, this documentation and the media. |
| **Sofia Gonçalves** | Project setup and graph data structures; loading pipes; network changes (removing and restoring reservoirs, stations and pipes, affected-city diffs); most of the terminal menu. |
| **Beatriz Bernardo** | Water-deficit report; balancing menu; Doxygen documentation and complexity notes. |

`Graph.h` and `MutablePriorityQueue.h` come from the course (original code by Gonçalo Leão, updated by the DA 2023/24 team).

## Links

- **Repository:** [github.com/SofiaX5/DA_1](https://github.com/SofiaX5/DA_1)
- **Presentation slides** (Portuguese): [`docs/slides.pdf`](docs/slides.pdf)
- **Demo clip:** [`docs/media/clips/visualizer-demo.mp4`](docs/media/clips/visualizer-demo.mp4)
- **Interactive visualizer:** [`docs/visualizer/index.html`](docs/visualizer/index.html) (runs locally)
