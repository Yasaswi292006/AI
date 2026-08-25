/*
    BONUS (Common Lab-Test Question): Bidirectional Search
    -----------------------------------------------------------
    Runs two simultaneous BFS searches: one FORWARD from the start, one
    BACKWARD from the goal. They stop as soon as their explored frontiers
    meet. For a graph with branching factor b and solution depth d, this
    reduces search from O(b^d) to roughly O(b^(d/2)) -- a big saving,
    which is exactly why it's a favourite "compare with BFS" question.

    Symbols: S start, G goal, R traversable, X blocked.
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

bool inBounds(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; }
bool isTraversable(int r, int c) { return grid[r][c] != 'X'; }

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

    pair<int,int> S = {-1,-1}, G = {-1,-1};
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 'S') S = {i, j};
            if (grid[i][j] == 'G') G = {i, j};
        }

    cout << "Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";
    cout << "\n--- Bidirectional Search ---\n";

    // BFS state for forward (from S) and backward (from G) searches
    vector<vector<int>> distF(rows, vector<int>(cols, -1)), distB(rows, vector<int>(cols, -1));
    vector<vector<pair<int,int>>> parF(rows, vector<pair<int,int>>(cols, {-1,-1}));
    vector<vector<pair<int,int>>> parB(rows, vector<pair<int,int>>(cols, {-1,-1}));

    queue<pair<int,int>> qF, qB;
    distF[S.first][S.second] = 0; qF.push(S);
    distB[G.first][G.second] = 0; qB.push(G);

    long long nodesExpanded = 0;
    pair<int,int> meetPoint = {-1, -1};

    auto expand = [&](queue<pair<int,int>> &q, vector<vector<int>> &dist,
                       vector<vector<pair<int,int>>> &par, vector<vector<int>> &otherDist) {
        int sz = q.size();
        for (int k = 0; k < sz; k++) {
            auto [r, c] = q.front(); q.pop();
            nodesExpanded++;
            if (otherDist[r][c] != -1) { meetPoint = {r, c}; return true; }

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (inBounds(nr, nc) && isTraversable(nr, nc) && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    par[nr][nc] = {r, c};
                    q.push({nr, nc});
                    if (otherDist[nr][nc] != -1) { meetPoint = {nr, nc}; return true; }
                }
            }
        }
        return false;
    };

    bool met = false;
    while (!qF.empty() && !qB.empty() && !met) {
        met = expand(qF, distF, parF, distB);
        if (!met) met = expand(qB, distB, parB, distF);
    }

    if (!met) {
        cout << "No path exists.\n";
        return 0;
    }

    // Reconstruct: S -> meetPoint using parF, then meetPoint -> G using parB (reversed)
    vector<pair<int,int>> forwardHalf, backwardHalf;
    pair<int,int> cur = meetPoint;
    while (!(cur.first == -1)) { forwardHalf.push_back(cur); cur = parF[cur.first][cur.second]; }
    reverse(forwardHalf.begin(), forwardHalf.end());

    cur = parB[meetPoint.first][meetPoint.second];
    while (!(cur.first == -1)) { backwardHalf.push_back(cur); cur = parB[cur.first][cur.second]; }
    // backwardHalf currently goes meetPoint's-neighbour -> ... -> G, already in correct order

    vector<pair<int,int>> fullPath = forwardHalf;
    fullPath.insert(fullPath.end(), backwardHalf.begin(), backwardHalf.end());

    cout << "Meeting point: (" << meetPoint.first << "," << meetPoint.second << ")\n";
    cout << "Total nodes expanded: " << nodesExpanded
         << "  (compare this with a plain single-direction BFS)\n";
    cout << "Route:\n";
    for (size_t i = 0; i < fullPath.size(); i++) {
        cout << "(" << fullPath[i].first << "," << fullPath[i].second << ")";
        if (i != fullPath.size() - 1) cout << " -> ";
    }
    cout << "\nTotal movements: " << (fullPath.size() - 1) << "\n";

    return 0;
}
