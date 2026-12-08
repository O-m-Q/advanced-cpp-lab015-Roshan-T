#include "../include/project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (containsVertex(vertex)) {
        return false;
    }

    adjacency_[vertex] = {};
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    if (containsEdge(from, to)) {
        return false;
    }

    adjacency_[from].push_back(to);
    weights_[{from, to}] = weight;

    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }

    for (const auto& neighbor : adjacency_[vertex]) {
        weights_.erase({vertex, neighbor});
    }

    for (auto& [cur, neighbors] : adjacency_) {
        auto it = std::find(neighbors.begin(), neighbors.end(), vertex);

        if (it != neighbors.end()) {
            neighbors.erase(it);
            weights_.erase({cur, vertex});
        }
    }

    adjacency_.erase(vertex);

    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsEdge(from, to)) {
        return false;
    }

    auto& neighbors = adjacency_[from];

    auto it = std::find(neighbors.begin(), neighbors.end(), to);

    if (it != neighbors.end()) {
        neighbors.erase(it);
    }

    weights_.erase({from, to});

    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from)) {
        return false;
    }

    const auto& neighbors = adjacency_.at(from);

    return std::find(neighbors.begin(), neighbors.end(), to) != neighbors.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return {};
    }

    std::vector<Vertex> result = adjacency_.at(vertex);
    std::sort(result.begin(), result.end());

    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto it = weights_.find({from, to});

    if (it == weights_.end()) {
        throw std::out_of_range("Edge does not exist");
    }

    return it->second;
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;

    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }

    std::sort(result.begin(), result.end());

    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;

    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }

    std::sort(result.begin(), result.end());

    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> result;

    if (!containsVertex(start)) {
        return result;
    }

    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        result.push_back(cur);

        for (const auto& neighbor : neighbors(cur)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::vector<Vertex> result;

    if (!containsVertex(start)){
        return result;
    }

    std::stack<Vertex> s;
    std::unordered_set<Vertex> visited;

    s.push(start);

    while (!s.empty()) {
        Vertex cur = s.top();
        s.pop();

        if (visited.find(cur) != visited.end()) {
            continue;
        }

        visited.insert(cur);
        result.push_back(cur);

        auto curNeighbors = neighbors(cur);

        for (auto it = curNeighbors.rbegin(); it != curNeighbors.rend(); ++it) {
            if (visited.find(*it) == visited.end()) {
                s.push(*it);
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    std::queue<Vertex> q;
    std::unordered_set<Vertex> visited;

    q.push(from);
    visited.insert(from);

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        if (cur == to) {
            return true;
        }

        for (const auto& neighbor : neighbors(cur)){
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    std::queue<Vertex> q;
    std::unordered_map<Vertex, Vertex> parent;
    std::unordered_set<Vertex> visited;

    q.push(from);
    visited.insert(from);

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        if (cur == to) {
            break;
        }

        for (const auto& neighbor : neighbors(cur)) {
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                parent[neighbor] = cur;
                q.push(neighbor);
            }
        }
    }

    if (visited.find(to) == visited.end()) {
        return {};
    }

    std::vector<Vertex> result;
    Vertex cur = to;

    while (cur != from){
        result.push_back(cur);
        cur = parent[cur];
    }

    result.push_back(from);

    std::reverse(result.begin(), result.end());

    return result;
}
