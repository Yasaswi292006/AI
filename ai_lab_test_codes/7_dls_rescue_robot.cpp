/*
    LAB: Uninformed Search - Depth-Limited Search (DLS)
    Problem: Rescue Robot

    Symbols:
        S - Start
        G - Goal / rescue target
        R - Traversable
        X - Blocked

    DLS behaves like DFS but does not expand beyond a given depth limit L.
    Successor order used: RIGHT, DOWN, LEFT, UP (as required).
    The current path (recursion stack) is tracked to avoid revisiting a
    state already on that path (prevents cycles).
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

// successor order: Right, Down, Left, Up
int dr[] = {0, 1, 0, -1};
int dc[] = {1, 0, -1, 0};
string dirName[] = {"RIGHT", "DOWN", "LEFT", "UP"};

int gr, gc;
int maxDepthReached = 0;
vector<pair<int,int>> expansionOrder;

enum ResultType { SUCCESS, CUTOFF, FAILURE };

bool inBounds(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; }
bool isTraversable(int r, int c) { return grid[r][c] != 'X'; }

// Recursive Depth-Limited Search
// onPath -> cells currently on the search path (to prevent cycles)
// path   -> accumulates the actual solution path if SUCCESS
ResultType dls(int r, int c, int depth, int limit,
                vector<vector<bool>> &onPath, vector<pair<int,int>> &path) {

    expansionOrder.push_back({r, c});
    maxDepthReached = max(maxDepthReached, depth);
    path.push_back({r, c});

    if (r == gr && c == gc) {
        return SUCCESS;
    }

    if (depth == limit) {
        path.pop_back();
        return CUTOFF;
    }

    onPath[r][c] = true;
    bool cutoffOccurred = false;

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (!inBounds(nr, nc)) continue;
        if (!isTraversable(nr, nc)) continue;
        if (onPath[nr][nc]) continue; // avoid cycles on current path

        ResultType res = dls(nr, nc, depth + 1, limit, onPath, path);
        if (res == SUCCESS) {
            onPath[r][c] = false;
            return SUCCESS;
        } else if (res == CUTOFF) {
            cutoffOccurred = true;
        }
    }

    onPath[r][c] = false;
    path.pop_back();

    return cutoffOccurred ? CUTOFF : FAILURE;
}

void runDLS(int sr, int sc, int limit) {
    cout << "--- Depth-Limited Search: Limit = " << limit << " ---\n";

    expansionOrder.clear();
    maxDepthReached = 0;
    vector<vector<bool>> onPath(rows, vector<bool>(cols, false));
    vector<pair<int,int>> path;

    ResultType result = dls(sr, sc, 0, limit, onPath, path);

    cout << "Nodes expanded: " << expansionOrder.size() << "\n";
    cout << "Maximum depth reached: " << maxDepthReached << "\n";

    if (result == SUCCESS) {
        cout << "Result: SUCCESS\n";
        cout << "Route:\n";
        for (size_t i = 0; i < path.size(); i++) {
            cout << "(" << path[i].first << "," << path[i].second << ")";
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << "\n";
        cout << "Solution depth / movements: " << (path.size() - 1) << "\n";
    } else if (result == CUTOFF) {
        cout << "Result: CUTOFF / Goal not found within depth limit\n";
        cout << "Maximum allowed depth: " << limit << "\n";
    } else {
        cout << "Result: FAILURE / No solution exists in the search space\n";
    }
    cout << "\n";
}

int main() {
    // Example grid (>= 10x10)
    grid = {
        "SRRXRRRRRR",
        "XXRXRXXXXR",
        "RRRXRRRRXR",
        "RXXXXXXRXR",
        "RRRRRRXRRR",
        "XXXXXRXXXR",
        "RRRRXRRRRR",
        "RXXRXXXXXR",
        "RRRRRRRRRR",
        "XXXXXXXXXG"
    };
    rows = grid.size();
    cols = grid[0].size();

    int sr = -1, sc = -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 'S') { sr = i; sc = j; }
            if (grid[i][j] == 'G') { gr = i; gc = j; }
        }

    cout << "Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";
    cout << "\n";

    // Run 1: insufficient limit
    runDLS(sr, sc, 18);

    // Run 2: sufficient limit
    runDLS(sr, sc, 25);

    cout << "Discussion:\n"
            "- DLS can fail to find an existing goal if the limit L is smaller\n"
            "  than the depth of the shallowest solution (Run 1).\n"
            "- Increasing L allows deeper exploration (more likely to find the\n"
            "  goal) but increases time and memory usage roughly exponentially\n"
            "  with L in the worst case (O(b^L) time, O(b*L) space).\n"
            "- Unlike plain DFS, DLS is guaranteed to terminate even in infinite\n"
            "  or very large state spaces because it stops expanding at depth L.\n"
            "- DLS is NOT guaranteed to return the shortest path; it returns the\n"
            "  first path found in successor order (Right, Down, Left, Up),\n"
            "  which may not be optimal.\n";

    return 0;
}
