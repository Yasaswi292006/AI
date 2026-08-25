/*
    BONUS (Common Lab-Test Question): Maze Solving using DFS
    -------------------------------------------------------------
    Depth-First Search finds *a* path (not necessarily the shortest) from
    start to goal by exploring as far as possible along each branch
    before backtracking. Useful to contrast with BFS (shortest path,
    Q1 parking problem) and with DLS (bounded DFS, Q2 rescue robot).

    Symbols: S start, G goal, R traversable road, X blocked.
*/

#include <bits/stdc++.h>
using namespace std;

int rows, cols;
vector<string> grid;
vector<vector<bool>> visited;
vector<pair<int,int>> path;
vector<pair<int,int>> expansionOrder;

int dr[] = {-1,1,0,0};
int dc[] = {0,0,-1,1};

bool inBounds(int r,int c){ return r>=0 && r<rows && c>=0 && c<cols; }

bool dfs(int r, int c, int gr, int gc) {
    visited[r][c] = true;
    expansionOrder.push_back({r,c});
    path.push_back({r,c});

    if (r == gr && c == gc) return true;

    for (int d = 0; d < 4; d++) {
        int nr = r+dr[d], nc = c+dc[d];
        if (inBounds(nr,nc) && grid[nr][nc] != 'X' && !visited[nr][nc]) {
            if (dfs(nr, nc, gr, gc)) return true;
        }
    }

    path.pop_back(); // backtrack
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
    visited.assign(rows, vector<bool>(cols, false));

    int sr=-1,sc=-1,gr=-1,gc=-1;
    for (int i=0;i<rows;i++) for (int j=0;j<cols;j++) {
        if (grid[i][j]=='S'){sr=i;sc=j;}
        if (grid[i][j]=='G'){gr=i;gc=j;}
    }

    cout << "Grid (" << rows << "x" << cols << "):\n";
    for (auto &row: grid) cout << row << "\n";
    cout << "\n--- Depth-First Search ---\n";

    bool found = dfs(sr, sc, gr, gc);

    cout << "Nodes expanded: " << expansionOrder.size() << "\n";
    if (found) {
        cout << "Result: SUCCESS\nRoute:\n";
        for (size_t i=0;i<path.size();i++) {
            cout << "(" << path[i].first << "," << path[i].second << ")";
            if (i != path.size()-1) cout << " -> ";
        }
        cout << "\nMovements: " << (path.size()-1) << "\n";
        cout << "\nNote: DFS finds *a* path, not necessarily the shortest one.\n"
                "Compare movement count with the BFS solution for the same grid.\n";
    } else {
        cout << "Result: No path exists.\n";
    }

    return 0;
}
