#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using Graph = std::map<std::string, std::map<std::string, int>>;

std::string trim(std::string value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}
std::string canonical(std::string value) {
    value = trim(std::move(value));
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

Graph loadMap(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) throw std::runtime_error("Could not open map file: " + filename);
    Graph graph;
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        const auto divider = line.find('|');
        if (divider == std::string::npos) throw std::runtime_error("Expected '|' on line " + std::to_string(lineNumber));
        const auto place = trim(line.substr(0, divider));
        if (place.empty()) throw std::runtime_error("Missing place name on line " + std::to_string(lineNumber));
        graph[place];
        std::stringstream neighbors(line.substr(divider + 1));
        std::string entry;
        while (std::getline(neighbors, entry, ',')) {
            entry = trim(entry);
            if (entry.empty()) continue;
            const auto colon = entry.rfind(':');
            if (colon == std::string::npos) throw std::runtime_error("Expected neighbor:meters on line " + std::to_string(lineNumber));
            const auto name = trim(entry.substr(0, colon));
            int meters = 0;
            try { meters = std::stoi(trim(entry.substr(colon + 1))); }
            catch (...) { throw std::runtime_error("Invalid distance on line " + std::to_string(lineNumber)); }
            if (name.empty() || meters <= 0) throw std::runtime_error("Names and distances must be positive on line " + std::to_string(lineNumber));
            graph[place][name] = meters;
            graph[name][place] = meters;
        }
    }
    if (graph.empty()) throw std::runtime_error("The map has no locations.");
    return graph;
}

struct Route { int distance; std::vector<std::string> places; };
Route shortestPath(const Graph& graph, const std::string& source, const std::string& destination) {
    std::map<std::string, int> distance;
    std::map<std::string, std::string> previous;
    for (const auto& [name, _] : graph) distance[name] = std::numeric_limits<int>::max();
    distance[source] = 0;
    using Item = std::pair<int, std::string>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> queue;
    queue.push({0, source});
    while (!queue.empty()) {
        const auto [cost, current] = queue.top(); queue.pop();
        if (cost != distance[current]) continue;
        if (current == destination) break;
        for (const auto& [next, weight] : graph.at(current)) {
            if (cost <= std::numeric_limits<int>::max() - weight && cost + weight < distance[next]) {
                distance[next] = cost + weight;
                previous[next] = current;
                queue.push({distance[next], next});
            }
        }
    }
    if (distance[destination] == std::numeric_limits<int>::max()) return {-1, {}};
    std::vector<std::string> path;
    for (std::string node = destination;; node = previous.at(node)) {
        path.push_back(node);
        if (node == source) break;
    }
    std::reverse(path.begin(), path.end());
    return {distance[destination], path};
}

const std::string* findPlace(const Graph& graph, const std::string& query) {
    const auto key = canonical(query);
    for (const auto& [name, _] : graph) if (canonical(name) == key) return &name;
    return nullptr;
}
void printPlaces(const Graph& graph) {
    std::cout << "Available locations:\n";
    for (const auto& [name, _] : graph) std::cout << "  - " << name << '\n';
}
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) == "--help") {
        std::cout << "Campus Route Planner\nUsage: route_planner <map-file>\nFind shortest walking routes between places.\n";
        return argc == 2 ? 0 : 1;
    }
    try {
        const auto graph = loadMap(argv[1]);
        std::cout << "Campus Route Planner — enter 'list' to see places, 'quit' to exit.\n";
        std::string start;
        while (true) {
            std::cout << "\nStart: ";
            if (!std::getline(std::cin, start) || canonical(start) == "quit") break;
            if (canonical(start) == "list") { printPlaces(graph); continue; }
            const auto* origin = findPlace(graph, start);
            if (!origin) { std::cout << "Unknown start location. Type 'list' to see choices.\n"; continue; }
            std::string end;
            std::cout << "Destination: ";
            if (!std::getline(std::cin, end)) break;
            const auto* target = findPlace(graph, end);
            if (!target) { std::cout << "Unknown destination. Type 'list' to see choices.\n"; continue; }
            const auto route = shortestPath(graph, *origin, *target);
            if (route.distance < 0) { std::cout << "No route connects those locations.\n"; continue; }
            std::cout << "Shortest route (" << route.distance << " m):\n  ";
            for (std::size_t i = 0; i < route.places.size(); ++i) {
                if (i) std::cout << " -> ";
                std::cout << route.places[i];
            }
            std::cout << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
    return 0;
}
