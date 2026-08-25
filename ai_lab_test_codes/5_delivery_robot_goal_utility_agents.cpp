/*
    LAB: Intelligent Agents
    Problem: Robot Delivery Agent
             Goal-Based Agent  vs  Utility-Based Agent

    Symbols:
        S - Robot starting position
        P - Package pickup location
        G - Delivery destination / goal
        R - Road (traversable)
        X - Blocked area / obstacle

    Part A - Goal-Based Agent:
        Uses BFS to find the SHORTEST route S -> P, then BFS again for P -> G.
        Only cares about reaching the goal, not the "quality" of the path.

    Part B - Utility-Based Agent:
        Each traversable cell has extra attributes: energy, risk, traffic.
        Cost(route) = w1*Distance + w2*Energy + w3*Risk + w4*Traffic
        w1=0.4, w2=0.3, w3=0.2, w4=0.1

        We generate the minimum-cost route using a Dijkstra-style search
        (a natural extension of uniform-cost search over the weighted grid)
        so that the agent can pick a path that may be LONGER in movements
        but has better (lower) overall utility cost than the shortest
        BFS path.
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;

// per-cell attributes for utility calculation
vector<vector<double>> energyMap, riskMap, trafficMap;

const double W1 = 0.4, W2 = 0.3, W3 = 0.2, W4 = 0.1;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

bool inBounds(int r, int c) { return r >= 0 && r < rows && c >= 0 && c < cols; }
bool isTraversable(int r, int c) { return grid[r][c] != 'X'; }

struct Point { int r, c; };

// ---------- Goal-Based Agent: BFS shortest route ----------
vector<Point> bfsRoute(Point start, Point goal) {
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<Point>> parent(rows, vector<Point>(cols, {-1,-1}));

    queue<Point> q;
    q.push(start);
    visited[start.r][start.c] = true;

    while (!q.empty()) {
        Point cur = q.front(); q.pop();
        if (cur.r == goal.r && cur.c == goal.c) break;

        for (int d = 0; d < 4; d++) {
            int nr = cur.r + dr[d], nc = cur.c + dc[d];
            if (inBounds(nr, nc) && isTraversable(nr, nc) && !visited[nr][nc]) {
                visited[nr][nc] = true;
                parent[nr][nc] = cur;
                q.push({nr, nc});
            }
        }
    }

    vector<Point> route;
    if (!visited[goal.r][goal.c]) return route; // unreachable

    Point cur = goal;
    while (!(cur.r == -1 && cur.c == -1)) {
        route.push_back(cur);
        cur = parent[cur.r][cur.c];
    }
    reverse(route.begin(), route.end());
    return route;
}

// ---------- Utility-Based Agent: min-cost route (Dijkstra over utility cost) ----------
// Cost to ENTER a cell (r,c) = w1*1 (distance) + w2*energy + w3*risk + w4*traffic
double cellCost(int r, int c) {
    return W1 * 1.0 + W2 * energyMap[r][c] + W3 * riskMap[r][c] + W4 * trafficMap[r][c];
}

vector<Point> minCostRoute(Point start, Point goal, double &totalCostOut) {
    vector<vector<double>> costSoFar(rows, vector<double>(cols, numeric_limits<double>::infinity()));
    vector<vector<Point>> parent(rows, vector<Point>(cols, {-1,-1}));

    typedef pair<double, Point> PQItem;
    auto cmp = [](const PQItem &a, const PQItem &b) { return a.first > b.first; };
    priority_queue<PQItem, vector<PQItem>, decltype(cmp)> pq(cmp);

    costSoFar[start.r][start.c] = 0.0;
    pq.push({0.0, start});

    while (!pq.empty()) {
        auto [curCost, cur] = pq.top(); pq.pop();
        if (curCost > costSoFar[cur.r][cur.c]) continue; // stale entry
        if (cur.r == goal.r && cur.c == goal.c) break;

        for (int d = 0; d < 4; d++) {
            int nr = cur.r + dr[d], nc = cur.c + dc[d];
            if (inBounds(nr, nc) && isTraversable(nr, nc)) {
                double newCost = curCost + cellCost(nr, nc);
                if (newCost < costSoFar[nr][nc]) {
                    costSoFar[nr][nc] = newCost;
                    parent[nr][nc] = cur;
                    pq.push({newCost, {nr, nc}});
                }
            }
        }
    }

    vector<Point> route;
    if (costSoFar[goal.r][goal.c] == numeric_limits<double>::infinity()) {
        totalCostOut = -1;
        return route;
    }

    totalCostOut = costSoFar[goal.r][goal.c];
    Point cur = goal;
    while (!(cur.r == -1 && cur.c == -1)) {
        route.push_back(cur);
        cur = parent[cur.r][cur.c];
    }
    reverse(route.begin(), route.end());
    return route;
}

void printRoute(const vector<Point> &route) {
    for (size_t i = 0; i < route.size(); i++) {
        cout << "(" << route[i].r << "," << route[i].c << ")";
        if (i != route.size() - 1) cout << " -> ";
    }
    cout << "\n";
}

double routeUtilityCost(const vector<Point> &route) {
    double total = 0.0;
    for (size_t i = 1; i < route.size(); i++) // cost incurred entering each cell after start
        total += cellCost(route[i].r, route[i].c);
    return total;
}

int main() {
    // Example grid (>= 10x10)
    grid = {
        "SRRXRRRRRR",
        "XXRRRXRXRR",
        "RRRXRRRPRR",
        "RXRRRXRRRX",
        "RRRXRRXRRR",
        "XRRRRRRRXR",
        "RRXRXRRRRR",
        "RRRRRXRXRR",
        "RXRRRRRRRR",
        "RRRXRRRRXG"
    };
    rows = grid.size();
    cols = grid[0].size();

    // Random-ish but fixed cost attributes for demonstration (seeded for reproducibility)
    energyMap.assign(rows, vector<double>(cols, 0));
    riskMap.assign(rows, vector<double>(cols, 0));
    trafficMap.assign(rows, vector<double>(cols, 0));

    mt19937 rng(42);
    uniform_real_distribution<double> distE(1, 5), distR(0, 4), distT(0, 3);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            energyMap[i][j] = round(distE(rng) * 10) / 10.0;
            riskMap[i][j] = round(distR(rng) * 10) / 10.0;
            trafficMap[i][j] = round(distT(rng) * 10) / 10.0;
        }

    Point S = {-1,-1}, P = {-1,-1}, G = {-1,-1};
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 'S') S = {i, j};
            if (grid[i][j] == 'P') P = {i, j};
            if (grid[i][j] == 'G') G = {i, j};
        }

    cout << "Delivery Grid (" << rows << "x" << cols << "):\n";
    for (auto &row : grid) cout << row << "\n";
    cout << "\n";

    // ---------------- Goal-Based Agent ----------------
    cout << "--- Goal-Based Agent (BFS) ---\n";
    vector<Point> routeToP = bfsRoute(S, P);
    vector<Point> routeToG = bfsRoute(P, G);

    cout << "Route to Package: "; printRoute(routeToP);
    cout << "Movements to Package: " << (routeToP.size() - 1) << "\n";
    cout << "Route to Destination: "; printRoute(routeToG);
    cout << "Movements to Destination: " << (routeToG.size() - 1) << "\n";
    cout << "Total Movements: " << (routeToP.size() - 1) + (routeToG.size() - 1) << "\n\n";

    // ---------------- Utility-Based Agent ----------------
    cout << "--- Utility-Based Agent (min-cost) ---\n";
    double cost1 = 0, cost2 = 0;
    vector<Point> uRouteToP = minCostRoute(S, P, cost1);
    vector<Point> uRouteToG = minCostRoute(P, G, cost2);

    cout << "Route to Package: "; printRoute(uRouteToP);
    cout << "Route to Destination: "; printRoute(uRouteToG);
    int totalMoves = (int)(uRouteToP.size() - 1) + (int)(uRouteToG.size() - 1);
    double totalCost = cost1 + cost2;
    cout << "Total Movements: " << totalMoves << "\n";
    cout << fixed << setprecision(2);
    cout << "Total Cost: " << totalCost << "\n\n";

    cout << "Comparison: The Utility-Based Agent may choose a longer route\n"
            "(more movements) than the Goal-Based Agent's shortest BFS route,\n"
            "if doing so results in a lower overall weighted cost\n"
            "(distance + energy + risk + traffic).\n";

    return 0;
}
