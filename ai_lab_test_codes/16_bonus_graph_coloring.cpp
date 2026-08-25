/*
    BONUS (Common Lab-Test Question): Graph Coloring (Backtracking / CSP)
    -------------------------------------------------------------------------
    Classic "problem solving using AI" / constraint-satisfaction example,
    often given alongside N-Queens as a backtracking-search question.

    Given a graph (adjacency matrix) and M available colors, assign a
    color to each vertex such that no two adjacent vertices share a
    color. Solved via backtracking (DFS over partial colorings, with
    pruning as soon as a conflict is detected).
*/

#include <bits/stdc++.h>
using namespace std;

int V, M; // number of vertices, number of colors
vector<vector<int>> adj;
vector<int> color;

bool isSafe(int v, int c) {
    for (int u = 0; u < V; u++)
        if (adj[v][u] && color[u] == c) return false;
    return true;
}

bool solve(int v) {
    if (v == V) return true; // all vertices colored

    for (int c = 1; c <= M; c++) {
        if (isSafe(v, c)) {
            color[v] = c;
            if (solve(v + 1)) return true;
            color[v] = 0; // backtrack
        }
    }
    return false;
}

int main() {
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of colors available: ";
    cin >> M;

    adj.assign(V, vector<int>(V, 0));
    color.assign(V, 0);

    cout << "Enter adjacency matrix (" << V << "x" << V << ", 0/1):\n";
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            cin >> adj[i][j];

    if (solve(0)) {
        cout << "\nSolution found:\n";
        for (int i = 0; i < V; i++)
            cout << "Vertex " << i << " -> Color " << color[i] << "\n";
    } else {
        cout << "\nNo solution exists with " << M << " colors.\n";
    }

    return 0;
}

/*
Sample Input (a 4-vertex graph, e.g. a square with one diagonal, needs 3 colors):
Vertices: 4
Colors: 3
Adjacency Matrix:
0 1 1 1
1 0 1 0
1 1 0 1
1 0 1 0

Sample Output:
Vertex 0 -> Color 1
Vertex 1 -> Color 2
Vertex 2 -> Color 3
Vertex 3 -> Color 1
*/
