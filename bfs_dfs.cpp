// c++ Implementation of BFS, Recursive DFS, and Iterative DFS

#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using Graph = std::unordered_map<std::string, std::vector<std::string>>;

// Breadth-First Search (Queue-based)
std::vector<std::string> bfs(const Graph& graph, const std::string& start) {
    std::vector<std::string> order;
    if (graph.find(start) == graph.end()) {
        return order;
    }

    std::unordered_set<std::string> visited;
    std::queue<std::string> q;

    visited.insert(start);
    q.push(start);

    while (!q.empty()) {
        std::string node = q.front();
        q.pop();
        order.push_back(node);

        auto it = graph.find(node);
        if (it == graph.end()) continue;

        for (const std::string& neighbor : it->second) {
            if (visited.insert(neighbor).second) {
                q.push(neighbor);
            }
        }
    }
    return order;
}

// Helper for Recursive DFS
void dfsHelper(const Graph& graph,
               const std::string& node,
               std::unordered_set<std::string>& visited,
               std::vector<std::string>& order) {
    visited.insert(node);
    order.push_back(node);

    auto it = graph.find(node);
    if (it == graph.end()) return;

    for (const std::string& neighbor : it->second) {
        if (visited.find(neighbor) == visited.end()) {
            dfsHelper(graph, neighbor, visited, order);
        }
    }
}

// Depth-First Search (Recursive)
std::vector<std::string> dfsRecursive(const Graph& graph, const std::string& start) {
    std::vector<std::string> order;
    if (graph.find(start) == graph.end()) {
        return order;
    }

    std::unordered_set<std::string> visited;
    dfsHelper(graph, start, visited, order);
    return order;
}

// Depth-First Search (Iterative, Stack-based)
std::vector<std::string> dfsIterative(const Graph& graph, const std::string& start) {
    std::vector<std::string> order;
    if (graph.find(start) == graph.end()) {
        return order;
    }

    std::unordered_set<std::string> visited;
    std::stack<std::string> st;
    st.push(start);

    while (!st.empty()) {
        std::string node = st.top();
        st.pop();

        // Insert returns {iterator, true} only if not previously visited
        if (!visited.insert(node).second) {
            continue;
        }
        order.push_back(node);

        auto it = graph.find(node);
        if (it == graph.end()) continue;

        // Push in reverse order so neighbors are visited in adjacency order
        const auto& neighbors = it->second;
        for (auto rIt = neighbors.rbegin(); rIt != neighbors.rend(); ++rIt) {
            if (visited.find(*rIt) == visited.end()) {
                st.push(*rIt);
            }
        }
    }
    return order;
}

void printOrder(const std::string& label, const std::vector<std::string>& order) {
    std::cout << label << ": ";
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::cout << order[i] << (i + 1 < order.size() ? " -> " : "\n");
    }
}

int main() {
    Graph sampleGraph = {
        {"A", {"B", "C"}},
        {"B", {"A", "D", "E"}},
        {"C", {"A", "F"}},
        {"D", {"B"}},
        {"E", {"B", "F"}},
        {"F", {"C", "E"}}
    };

    printOrder("BFS          ", bfs(sampleGraph, "A"));
    printOrder("DFS (rec)    ", dfsRecursive(sampleGraph, "A"));
    printOrder("DFS (iter)   ", dfsIterative(sampleGraph, "A"));

    return 0;
}