/*
    BONUS (Common Lab-Test Question): Missionaries and Cannibals Problem
    ---------------------------------------------------------------------
    Classic state-space search problem, frequently paired with the Water
    Jug problem in "Problem Solving using AI" labs.

    3 missionaries and 3 cannibals must cross a river using a boat that
    holds at most 2 people. On neither bank can cannibals outnumber
    missionaries (if any missionaries are present).

    State: (M_left, C_left, Boat_side)  where Boat_side = 1 means boat on
    left bank, 0 means boat on right bank. M_right, C_right are derived.

    Solved using BFS to find the shortest sequence of crossings.
*/

#include <bits/stdc++.h>
using namespace std;

const int TOTAL_M = 3, TOTAL_C = 3;

struct State {
    int m, c, boat; // missionaries & cannibals on LEFT bank, boat position (1=left,0=right)
    bool operator==(const State &o) const { return m==o.m && c==o.c && boat==o.boat; }
};

struct StateHash {
    size_t operator()(const State &s) const {
        return s.m * 100 + s.c * 10 + s.boat;
    }
};

bool isValid(int m, int c) {
    if (m < 0 || m > TOTAL_M || c < 0 || c > TOTAL_C) return false;
    // On left bank: if missionaries present, they must not be outnumbered
    if (m > 0 && c > m) return false;
    int mr = TOTAL_M - m, cr = TOTAL_C - c;
    if (mr > 0 && cr > mr) return false;
    return true;
}

int main() {
    State start = {TOTAL_M, TOTAL_C, 1};
    State goal  = {0, 0, 0};

    // possible boat loads: (missionaries, cannibals) moved
    vector<pair<int,int>> moves = {{1,0},{2,0},{0,1},{0,2},{1,1}};

    queue<State> q;
    unordered_map<State, State, StateHash> parent;
    unordered_map<State, string, StateHash> actionTaken;
    unordered_set<State, StateHash> visited;

    q.push(start);
    visited.insert(start);

    bool found = false;

    while (!q.empty() && !found) {
        State cur = q.front(); q.pop();
        if (cur == goal) { found = true; break; }

        for (auto &mv : moves) {
            int dm = mv.first, dc = mv.second;
            State next = cur;
            if (cur.boat == 1) { // boat on left -> move to right
                next.m = cur.m - dm;
                next.c = cur.c - dc;
                next.boat = 0;
            } else { // boat on right -> move to left
                next.m = cur.m + dm;
                next.c = cur.c + dc;
                next.boat = 1;
            }

            if (!isValid(next.m, next.c)) continue;
            if (visited.count(next)) continue;

            visited.insert(next);
            parent[next] = cur;
            string dir = (cur.boat == 1) ? "Left -> Right" : "Right -> Left";
            actionTaken[next] = to_string(dm) + " missionary(ies), " +
                                 to_string(dc) + " cannibal(s) cross " + dir;
            q.push(next);
        }
    }

    if (!found) {
        cout << "No solution found.\n";
        return 0;
    }

    // reconstruct
    vector<pair<State,string>> path;
    State cur = goal;
    while (!(cur == start)) {
        path.push_back({cur, actionTaken[cur]});
        cur = parent[cur];
    }
    path.push_back({start, "START"});
    reverse(path.begin(), path.end());

    cout << "Missionaries and Cannibals - Solution (" << path.size()-1 << " crossings):\n\n";
    for (size_t i = 0; i < path.size(); i++) {
        cout << i << ". " << path[i].second
             << "  =>  Left bank: M=" << path[i].first.m << " C=" << path[i].first.c
             << " | Right bank: M=" << TOTAL_M - path[i].first.m
             << " C=" << TOTAL_C - path[i].first.c
             << " | Boat: " << (path[i].first.boat ? "Left" : "Right") << "\n";
    }

    return 0;
}
