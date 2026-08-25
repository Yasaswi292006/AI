/*
    BONUS (Classic AIMA Textbook Question): Romania Map Route Finding
    ---------------------------------------------------------------------
    THE most famous example in Russell & Norvig's AI textbook, used to
    introduce uninformed search. Find a route from Arad to Bucharest
    using a real (textbook) road-distance graph, comparing BFS, DFS, and
    Uniform Cost Search (UCS uses the real road distances as edge costs).

    Extremely likely to appear as a conceptual / graph-based question
    since it's the canonical example every AI course uses.
*/

#include <bits/stdc++.h>
using namespace std;

// Romania map (AIMA), edges with road distances
map<string, vector<pair<string,int>>> graph = {
    {"Arad", {{"Zerind",75},{"Sibiu",140},{"Timisoara",118}}},
    {"Zerind", {{"Arad",75},{"Oradea",71}}},
    {"Oradea", {{"Zerind",71},{"Sibiu",151}}},
    {"Sibiu", {{"Arad",140},{"Oradea",151},{"Fagaras",99},{"RimnicuVilcea",80}}},
    {"Timisoara", {{"Arad",118},{"Lugoj",111}}},
    {"Lugoj", {{"Timisoara",111},{"Mehadia",70}}},
    {"Mehadia", {{"Lugoj",70},{"Drobeta",75}}},
    {"Drobeta", {{"Mehadia",75},{"Craiova",120}}},
    {"Craiova", {{"Drobeta",120},{"RimnicuVilcea",146},{"Pitesti",138}}},
    {"RimnicuVilcea", {{"Sibiu",80},{"Craiova",146},{"Pitesti",97}}},
    {"Fagaras", {{"Sibiu",99},{"Bucharest",211}}},
    {"Pitesti", {{"RimnicuVilcea",97},{"Craiova",138},{"Bucharest",101}}},
    {"Bucharest", {{"Fagaras",211},{"Pitesti",101},{"Giurgiu",90},{"Urziceni",85}}},
    {"Giurgiu", {{"Bucharest",90}}},
    {"Urziceni", {{"Bucharest",85},{"Hirsova",98},{"Vaslui",142}}},
};

vector<string> bfsRoute(const string &start, const string &goal) {
    queue<string> q;
    map<string,string> parent;
    set<string> visited;
    q.push(start); visited.insert(start);
    while (!q.empty()) {
        string cur = q.front(); q.pop();
        if (cur == goal) break;
        for (auto &[next, cost] : graph[cur]) {
            if (!visited.count(next)) {
                visited.insert(next);
                parent[next] = cur;
                q.push(next);
            }
        }
    }
    vector<string> path;
    if (!visited.count(goal)) return path;
    string cur = goal;
    while (cur != start) { path.push_back(cur); cur = parent[cur]; }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}

vector<string> dfsRoute(const string &start, const string &goal) {
    vector<string> path;
    set<string> visited;
    function<bool(string)> dfs = [&](string cur) -> bool {
        path.push_back(cur);
        visited.insert(cur);
        if (cur == goal) return true;
        for (auto &[next, cost] : graph[cur]) {
            if (!visited.count(next)) {
                if (dfs(next)) return true;
            }
        }
        path.pop_back();
        return false;
    };
    dfs(start);
    return path;
}

pair<vector<string>,int> ucsRoute(const string &start, const string &goal) {
    map<string,int> dist;
    map<string,string> parent;
    for (auto &[k, v] : graph) dist[k] = INT_MAX;
    dist[start] = 0;

    typedef pair<int,string> Item;
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    pq.push({0, start});
    set<string> settled;

    while (!pq.empty()) {
        auto [d, cur] = pq.top(); pq.pop();
        if (settled.count(cur)) continue;
        settled.insert(cur);
        if (cur == goal) break;

        for (auto &[next, cost] : graph[cur]) {
            if (dist[cur] + cost < dist[next]) {
                dist[next] = dist[cur] + cost;
                parent[next] = cur;
                pq.push({dist[next], next});
            }
        }
    }

    vector<string> path;
    if (dist[goal] == INT_MAX) return {path, -1};
    string cur = goal;
    while (cur != start) { path.push_back(cur); cur = parent[cur]; }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return {path, dist[goal]};
}

void printPath(const vector<string> &path) {
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << "\n";
}

int main() {
    string start = "Arad", goal = "Bucharest";

    cout << "Romania Map Route Finding: " << start << " -> " << goal << "\n\n";

    cout << "--- BFS Route ---\n";
    auto bfsPath = bfsRoute(start, goal);
    printPath(bfsPath);
    cout << "Number of edges (movements): " << (bfsPath.size() - 1) << "\n\n";

    cout << "--- DFS Route ---\n";
    auto dfsPath = dfsRoute(start, goal);
    printPath(dfsPath);
    cout << "Number of edges (movements): " << (dfsPath.size() - 1)
         << "  (DFS explores depth-first; may not be shortest/cheapest)\n\n";

    cout << "--- UCS Route (minimum real road distance) ---\n";
    auto [ucsPath, totalCost] = ucsRoute(start, goal);
    printPath(ucsPath);
    cout << "Total road distance (cost): " << totalCost << " km\n\n";

    cout << "Note: BFS minimizes number of edges (hops), UCS minimizes total\n"
            "path COST (road distance) which can differ from BFS's route.\n"
            "This is the classic AIMA example distinguishing the two.\n";

    return 0;
}
