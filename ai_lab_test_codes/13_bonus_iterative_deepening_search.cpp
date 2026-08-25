/*
    BONUS (Very Likely Lab-Test Question): Iterative Deepening Search (IDS)
    -------------------------------------------------------------------------
    IDS runs Depth-Limited Search repeatedly with increasing depth limits
    (0, 1, 2, 3, ...) until a solution is found. It combines:
        - DFS's low memory usage: O(b*d)
        - BFS's completeness and optimality (for unweighted graphs): it
          finds the SHALLOWEST (shortest) solution, since it tries limit=0
          first, then 1, then 2, etc.

    This is the standard follow-up question after Depth-Limited Search,
    since IDS is literally built on top of DLS.

    Symbols: S start, G goal, R traversable, X blocked.
    Successor order: Right, Down, Left, Up (kept same as the DLS lab).
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;
int gr, gc;

int dr[] = {0, 1, 0, -1};
int dc[] = {1, 0, -1, 0};

bool inBounds(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; }
bool isTraversable(int r, int c) { return grid[r][c] != 'X'; }

long long nodesExpandedThisRun = 0;

// Depth-limited search helper used internally by IDS
bool dls(int r, int c, int depth, int limit,
         vector<vector<bool>> &onPath, vector<pair<int,int>> &path) {

    nodesExpandedThisRun++;
    path.push_back({r, c});

    if (r == gr && c == gc) return true;
    if (depth == limit) { path.pop_back(); return false; }

    onPath[r][c] = true;
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (!inBounds(nr, nc) || !isTraversable(nr, nc) || onPath[nr][nc]) continue;
        if (dls(nr, nc, depth + 1, limit, onPath, path)) {
            onPath[r][c] = false;
            return true;
        }
    }
    onPath[r][c] = false;
    path.pop_back();
    return false;
}

int main() {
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
    cout << "\n--- Iterative Deepening Search ---\n";

    int maxLimit = rows * cols; // upper safety bound
    long long totalNodesExpanded = 0;

    for (int limit = 0; limit <= maxLimit; limit++) {
        vector<vector<bool>> onPath(rows, vector<bool>(cols, false));
        vector<pair<int,int>> path;
        nodesExpandedThisRun = 0;

        bool found = dls(sr, sc, 0, limit, onPath, path);
        totalNodesExpanded += nodesExpandedThisRun;

        cout << "Depth limit " << limit << ": nodes expanded this iteration = "
             << nodesExpandedThisRun << (found ? "  -> GOAL FOUND\n" : "\n");

        if (found) {
            cout << "\nResult: SUCCESS\nRoute:\n";
            for (size_t i = 0; i < path.size(); i++) {
                cout << "(" << path[i].first << "," << path[i].second << ")";
                if (i != path.size() - 1) cout << " -> ";
            }
            cout << "\nSolution depth / movements: " << (path.size() - 1) << "\n";
            cout << "Total nodes expanded across all iterations: " << totalNodesExpanded << "\n";
            cout << "\nNote: IDS is guaranteed to find the SHALLOWEST (shortest, for\n"
                    "unweighted graphs) solution, like BFS, but uses only O(b*d)\n"
                    "memory like DFS -- at the cost of re-expanding shallow nodes\n"
                    "multiple times across iterations.\n";
            return 0;
        }
    }

    cout << "Result: No path exists (goal unreachable).\n";
    return 0;
}
