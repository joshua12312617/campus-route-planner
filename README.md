# Campus Route Planner

A C++17 command-line route planner that finds the fastest walking path between campus locations. It models paths as weighted edges and uses Dijkstra's algorithm.

## Features

- Add locations and weighted paths from a simple text map
- Find shortest routes with total distance and step-by-step directions
- Detect unknown places and disconnected destinations
- Sample campus map and built-in demonstration mode
- No third-party dependencies

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/route_planner data/campus.txt
```

On Windows, run `build\\Debug\\route_planner.exe data/campus.txt` with a Visual Studio generator, or `build\\route_planner.exe` with MinGW.

## Map format

Each non-empty line contains `PLACE | NEIGHBOR:METERS, NEIGHBOR:METERS`. Place names are case-insensitive. Example:

```text
Library | Student Center:120, Lab:80
```

A path is treated as bidirectional. Run with `--help` for details.
