/*
    LAB: Uninformed Search - Breadth-First Search (BFS)
    Problem: Smart Parking System

    Symbols:
        E - Entrance (start)
        A - Available parking space (goal)
        O - Occupied parking space (blocked)
        R - Road (traversable)
        X - Blocked area / wall (blocked)

    BFS explores the grid level by level from the entrance so the FIRST
    available parking space 'A' popped from the queue is guaranteed to be
    one of the nearest reachable spaces (since all moves have equal cost).
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

bool isValid(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
    char ch = grid[r][c];
    return (ch == 'R' || ch == 'A' || ch == 'E'); // traversable cells
}

int main() {
    // Example grid (>= 10 x 10), matching the assignment's style.
    grid = {
        "ERRXAXXRRR",
        "RARRXRRXRA",
        "RXOXRRRRXR",
        "RRRXRXXRXR",
        "XRRRRRXRRR",
        "RXXRRRXXXR",
        "RRXRXRRRRR",
        "XXXRXXXXXR",
        "RRRRRRRRRR",
        "RXXXXXXXXA"
    };

    rows = grid.size();
    cols = grid[0].size();

    cout << "Parking Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";
    cout << "\n";

    // Locate entrance
    int sr = -1, sc = -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (grid[i][j] == 'E') { sr = i; sc = j; }

    if (sr == -1) {
        cout << "No entrance 'E' found in the grid.\n";
        return 0;
    }

    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<pair<int,int>>> parent(rows, vector<pair<int,int>>(cols, {-1,-1}));

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    string dirName[] = {"UP", "DOWN", "LEFT", "RIGHT"};

    queue<pair<int,int>> q;
    q.push({sr, sc});
    visited[sr][sc] = true;

    pair<int,int> foundSpace = {-1, -1};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();

        if (grid[r][c] == 'A') {
            foundSpace = {r, c};
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (isValid(nr, nc) && !visited[nr][nc]) {
                visited[nr][nc] = true;
                parent[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }

    if (foundSpace.first == -1) {
        cout << "No reachable available parking space found.\n";
        return 0;
    }

    // Reconstruct route
    vector<pair<int,int>> route;
    pair<int,int> cur = foundSpace;
    while (cur.first != -1) {
        route.push_back(cur);
        cur = parent[cur.first][cur.second];
    }
    reverse(route.begin(), route.end());

    cout << "Nearest available parking space: (" << foundSpace.first << ", "
         << foundSpace.second << ")\n";
    cout << "Number of movements required: " << (route.size() - 1) << "\n";
    cout << "Route: ";
    for (size_t i = 0; i < route.size(); i++) {
        cout << "(" << route[i].first << ", " << route[i].second << ")";
        if (i != route.size() - 1) cout << " -> ";
    }
    cout << "\n";

    return 0;
}
