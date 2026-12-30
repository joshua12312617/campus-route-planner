# Campus Route Planner

Find the shortest walk between two places on a text map. The C++17 program uses Dijkstra's algorithm to minimize **distance in meters** and prints each stop along the route.

## Build and run

Use CMake 3.16 or newer and a C++17 compiler. From the repository root, build the program and load the [sample map](data/campus.txt).

```sh
cmake -S . -B build
cmake --build build --config Release
./build/route_planner data/campus.txt
```

With a Visual Studio generator on Windows, run `.\build\Release\route_planner.exe data\campus.txt` after the build. With MinGW, use `.\build\route_planner.exe data\campus.txt`.

## Try a route

At the prompts, enter `Main Gate` and then `Computer Lab`.

```text
Start: Main Gate
Destination: Computer Lab
Shortest route (280 m):
  Main Gate -> Student Center -> Cafeteria -> Computer Lab
```

Going through the cafeteria saves 20 m compared with walking straight from the Student Center to the Computer Lab. At the next `Start:` prompt, type `list` to see all locations or `quit` to exit. Queries ignore capitalization and surrounding spaces.

## Make your own map

Save the following as `map.txt` and pass that file in place of `data/campus.txt`.

```text
# Distances are positive whole meters
Library | Student Center:120, Lab:80
Lab | Student Center:30
Garden |
```

- Each line gives a place, a vertical bar and a comma-separated list of `neighbor:meters` pairs. Blank lines and lines beginning with `#` are ignored.
- Each edge works in both directions. List it once and use consistent spelling and capitalization in the file.
- `Library` to `Student Center` takes 110 m via `Lab`. `Garden` is a known place with no connecting paths, so the program reports that no route exists.

If you see `Could not open map file`, check the path relative to the directory where you launched the program. The parser and route search are in [src/main.cpp](src/main.cpp).
