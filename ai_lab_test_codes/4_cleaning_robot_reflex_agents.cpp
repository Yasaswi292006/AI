/*
    LAB: Intelligent Agents
    Problem: Smart Cleaning Robot
             Simple Reflex Agent  vs  Model-Based Reflex Agent (with State)

    Symbols:
        S - Start position
        D - Dirty cell
        C - Clean cell
        X - Blocked area / wall

    Simple Reflex Agent:
        - Decides purely from the CURRENT percept (current cell content).
        - If dirty -> CLEAN.
        - If clean -> move to a RANDOMLY chosen valid neighbouring cell.
          (Note: a purely fixed, deterministic priority order such as
          always "Up,Right,Down,Left" causes the agent to oscillate
          forever between two cells once it has no memory to break the
          tie - a well-known limitation of simple reflex agents. Random
          selection among valid moves is the standard way this scenario
          is implemented so the agent can still eventually wander over
          the whole grid, while still using NO stored state/memory.)
        - The agent must not store information about previously visited
          cells, so it may - and typically does - revisit already
          explored cells many times.

    Model-Based Reflex Agent:
        - Maintains an internal model: visited[][] and cleaned[][].
        - If current cell is dirty -> CLEAN, mark cleaned.
        - Else prefers an UNVISITED valid neighbour (using the same
          priority order) to avoid unnecessary repeated movement.
        - If all neighbours are visited, it falls back to any valid
          neighbour (so it can still backtrack when stuck).
        - Stops once all reachable dirty cells are cleaned.
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

bool inBounds(int r, int c) {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}
bool isBlocked(int r, int c) {
    return grid[r][c] == 'X';
}

int countDirty() {
    int cnt = 0;
    for (auto &row : grid) for (char ch : row) if (ch == 'D') cnt++;
    return cnt;
}

// direction order (used as tie-break order after random shuffling): Up, Right, Down, Left
int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};
string dirName[] = {"UP", "RIGHT", "DOWN", "LEFT"};

void simpleReflexAgent(vector<string> g, int sr, int sc) {
    cout << "\n--- Simple Reflex Agent ---\n";
    int r = sr, c = sc;
    int totalDirty = 0;
    for (auto &row : g) for (char ch : row) if (ch == 'D') totalDirty++;

    int cleaned = 0, movements = 0, totalActions = 0, repeatedVisits = 0;
    vector<vector<int>> visitCount(rows, vector<int>(cols, 0));
    visitCount[r][c]++;

    int maxSteps = rows * cols * 200; // safety cap (agent itself has no memory)
    int steps = 0;
    mt19937 rng(1); // fixed seed for reproducible runs

    while (cleaned < totalDirty && steps < maxSteps) {
        steps++;
        if (g[r][c] == 'D') {
            // CLEAN action
            g[r][c] = 'C';
            cleaned++;
            totalActions++;
            continue;
        }

        // Current cell clean -> pick a RANDOM valid neighbouring cell (no memory used)
        vector<pair<int,int>> validMoves;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (inBounds(nr, nc) && !isBlocked(nr, nc)) validMoves.push_back({nr, nc});
        }
        if (validMoves.empty()) break; // stuck (shouldn't happen in a connected grid)

        uniform_int_distribution<int> dist(0, (int)validMoves.size() - 1);
        auto [nr, nc] = validMoves[dist(rng)];
        r = nr; c = nc;
        movements++;
        totalActions++;
        visitCount[r][c]++;
        if (visitCount[r][c] > 1) repeatedVisits++;
    }

    cout << "Dirty cells cleaned: " << cleaned << "\n";
    cout << "Movements: " << movements << "\n";
    cout << "Total actions: " << totalActions << "\n";
    cout << "Repeated visits: " << repeatedVisits << "\n";
    if (steps >= maxSteps)
        cout << "(Note: hit safety step cap - shows how inefficient memory-less "
                "random wandering can be vs. the model-based agent below.)\n";
}

// BFS over the grid's connectivity to find the shortest path from (sr,sc) to the
// NEAREST cell satisfying targetPredicate. Returns the path (excluding start cell);
// empty if no such cell is reachable.
vector<pair<int,int>> bfsToNearest(int sr, int sc,
                                    function<bool(int,int)> targetPredicate) {
    vector<vector<bool>> seen(rows, vector<bool>(cols, false));
    vector<vector<pair<int,int>>> parent(rows, vector<pair<int,int>>(cols, {-1,-1}));
    queue<pair<int,int>> q;
    q.push({sr, sc});
    seen[sr][sc] = true;

    pair<int,int> target = {-1, -1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (!(r == sr && c == sc) && targetPredicate(r, c)) { target = {r, c}; break; }
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (inBounds(nr, nc) && !isBlocked(nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true;
                parent[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }

    vector<pair<int,int>> path;
    if (target.first == -1) return path; // unreachable
    pair<int,int> cur = target;
    while (!(cur.first == sr && cur.second == sc)) {
        path.push_back(cur);
        cur = parent[cur.first][cur.second];
    }
    reverse(path.begin(), path.end());
    return path;
}

void modelBasedReflexAgent(vector<string> g, int sr, int sc) {
    cout << "\n--- Model-Based Reflex Agent ---\n";
    int r = sr, c = sc;
    int totalDirty = 0;
    for (auto &row : g) for (char ch : row) if (ch == 'D') totalDirty++;

    int cleaned = 0, movements = 0, totalActions = 0, repeatedVisits = 0;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<bool>> cleanedMap(rows, vector<bool>(cols, false));
    vector<vector<bool>> isDirty(rows, vector<bool>(cols, false));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (g[i][j] == 'D') isDirty[i][j] = true;

    visited[r][c] = true;

    while (cleaned < totalDirty) {
        if (isDirty[r][c] && !cleanedMap[r][c]) {
            // CLEAN action
            g[r][c] = 'C';
            cleanedMap[r][c] = true;
            cleaned++;
            totalActions++;
            continue;
        }

        // Use internal model to plan a route to the nearest UNVISITED cell
        // (systematic exploration). If everywhere reachable has been visited
        // but dirty cells remain uncleaned (shouldn't normally happen since a
        // dirty cell would have been visited & cleaned already), fall back to
        // heading toward the nearest still-dirty cell directly.
        vector<pair<int,int>> path = bfsToNearest(r, c,
            [&](int rr, int cc){ return !visited[rr][cc]; });

        if (path.empty()) {
            path = bfsToNearest(r, c,
                [&](int rr, int cc){ return isDirty[rr][cc] && !cleanedMap[rr][cc]; });
        }

        if (path.empty()) break; // no reachable unvisited/dirty cell left -> done or unreachable

        // Move ONE step along the planned route (re-planning each time keeps the
        // agent reactive, consistent with it being a reflex agent with state,
        // not a full offline planner).
        auto [nr, nc] = path[0];
        r = nr; c = nc;
        movements++;
        totalActions++;
        if (visited[r][c]) repeatedVisits++;
        visited[r][c] = true;
    }

    cout << "Dirty cells cleaned: " << cleaned << "\n";
    cout << "Movements: " << movements << "\n";
    cout << "Total actions: " << totalActions << "\n";
    cout << "Repeated visits: " << repeatedVisits << "\n";
}

int main() {
    // Example grid (>= 10x10)
    grid = {
        "SCDCXCCDCC",
        "CXCCCCXCDC",
        "DCCXDCCCCC",
        "CCXCCCDXCC",
        "CDCCXCCCCD",
        "CCCDCCXCCC",
        "XCCCCDCCXC",
        "CCDXCCCDCC",
        "CXCCDCCCCC",
        "DCCCCXCCDC"
    };
    rows = grid.size();
    cols = grid[0].size();

    int sr = -1, sc = -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (grid[i][j] == 'S') { sr = i; sc = j; }

    cout << "Initial Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";

    // grid[sr][sc] is 'S' - treat it as clean/traversable for movement checks;
    // create a working copy where S counts as a normal clean cell for isBlocked checks
    vector<string> workGrid = grid;

    simpleReflexAgent(workGrid, sr, sc);
    modelBasedReflexAgent(workGrid, sr, sc);

    return 0;
}
