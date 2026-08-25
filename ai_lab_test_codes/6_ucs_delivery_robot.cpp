/*
    LAB: Uninformed Search - Uniform Cost Search (UCS)
    Problem: Cost-Aware Delivery Robot

    Symbols & traversal cost:
        S - Start (cost 0)
        G - Goal (cost 1)
        R - Normal road (cost 1)
        M - Moderate-cost road (cost 3)
        T - High-cost / traffic-congested cell (cost 5)
        X - Blocked (not traversable)

    UCS always expands the frontier node with the smallest accumulated
    path cost g(n), using a priority queue (min-heap). If a cheaper path
    to an already-discovered state is found, its cost/parent is updated.
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

int stepCost(char ch) {
    switch (ch) {
        case 'S': return 0;
        case 'G': return 1;
        case 'R': return 1;
        case 'M': return 3;
        case 'T': return 5;
        default:  return -1; // X or invalid
    }
}

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

int main() {
    // Example grid (>= 10x10)
    grid = {
        "SRRTTRRRRR",
        "XXRTXRXXXR",
        "RRRTRRRRXR",
        "RXXTRXXRXR",
        "RRRRRRXRRR",
        "RXXXXRXXXR",
        "RRRRXRRRRR",
        "XXXRXXXXXR",
        "RRRRRRRRRR",
        "RXXXXXXXXG"
    };
    rows = grid.size();
    cols = grid[0].size();

    int sr = -1, sc = -1, gr = -1, gc = -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 'S') { sr = i; sc = j; }
            if (grid[i][j] == 'G') { gr = i; gc = j; }
        }

    cout << "Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";
    cout << "\n--- Uniform Cost Search ---\n";
    cout << "Start: (" << sr << "," << sc << ")\n";
    cout << "Goal: (" << gr << "," << gc << ")\n\n";

    vector<vector<int>> gCost(rows, vector<int>(cols, INT_MAX));
    vector<vector<pair<int,int>>> parent(rows, vector<pair<int,int>>(cols, {-1,-1}));
    vector<vector<bool>> settled(rows, vector<bool>(cols, false));

    // min-heap ordered by g(n)
    typedef tuple<int,int,int> Item; // (cost, r, c)
    priority_queue<Item, vector<Item>, greater<Item>> pq;

    gCost[sr][sc] = 0;
    pq.push({0, sr, sc});

    cout << "Node expansion order (r,c) [g(n)]:\n";

    bool goalReached = false;

    while (!pq.empty()) {
        auto [cost, r, c] = pq.top(); pq.pop();

        if (settled[r][c]) continue; // outdated entry
        settled[r][c] = true;

        cout << "(" << r << "," << c << ")[" << cost << "] ";

        if (r == gr && c == gc) {
            goalReached = true;
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (grid[nr][nc] == 'X') continue;
            if (settled[nr][nc]) continue;

            int newCost = cost + stepCost(grid[nr][nc]);
            if (newCost < gCost[nr][nc]) {
                gCost[nr][nc] = newCost;
                parent[nr][nc] = {r, c};
                pq.push({newCost, nr, nc});
            }
        }
    }
    cout << "\n\n";

    if (!goalReached) {
        cout << "No path exists\n";
        return 0;
    }

    // reconstruct path
    vector<pair<int,int>> path;
    pair<int,int> cur = {gr, gc};
    while (cur.first != -1) {
        path.push_back(cur);
        cur = parent[cur.first][cur.second];
    }
    reverse(path.begin(), path.end());

    cout << "Minimum-cost route:\n";
    for (size_t i = 0; i < path.size(); i++) {
        cout << "(" << path[i].first << "," << path[i].second << ")";
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << "\n";
    cout << "Total movements: " << (path.size() - 1) << "\n";
    cout << "Total path cost: " << gCost[gr][gc] << "\n";

    return 0;
}
