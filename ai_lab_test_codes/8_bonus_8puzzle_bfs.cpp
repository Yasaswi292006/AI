/*
    BONUS (Common Lab-Test Question): 8-Puzzle Problem using BFS
    ---------------------------------------------------------------
    Classic uninformed search state-space problem. The state is a 3x3
    board with tiles 1-8 and a blank (0). We use BFS to find the
    shortest sequence of moves from the start state to the goal state.

    Very frequently asked alongside Water Jug / BFS-DFS labs.
*/

#include <bits/stdc++.h>
using namespace std;

typedef array<int,9> State;

State goal = {1,2,3,4,5,6,7,8,0};

int dr[] = {-1,1,0,0};
int dc[] = {0,0,-1,1};
string dirName[] = {"UP","DOWN","LEFT","RIGHT"};

string stateToStr(const State &s) {
    string r;
    for (int x : s) r += to_string(x) + ",";
    return r;
}

void printState(const State &s) {
    for (int i = 0; i < 9; i++) {
        cout << (s[i] == 0 ? "_" : to_string(s[i])) << " ";
        if (i % 3 == 2) cout << "\n";
    }
}

int main() {
    // Example solvable start state
    State start = {1,2,3,4,0,6,7,5,8};

    cout << "Start State:\n"; printState(start);
    cout << "\nGoal State:\n"; printState(goal);
    cout << "\n";

    if (start == goal) {
        cout << "Already at goal state!\n";
        return 0;
    }

    queue<State> q;
    map<string, string> parent;      // state -> parent state key
    map<string, string> actionTaken; // state -> action used
    set<string> visited;

    q.push(start);
    visited.insert(stateToStr(start));
    parent[stateToStr(start)] = "";

    bool found = false;
    State goalState;

    while (!q.empty() && !found) {
        State cur = q.front(); q.pop();
        int pos = find(cur.begin(), cur.end(), 0) - cur.begin();
        int r = pos / 3, c = pos % 3;

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3) continue;

            State next = cur;
            swap(next[r*3+c], next[nr*3+nc]);
            string key = stateToStr(next);

            if (!visited.count(key)) {
                visited.insert(key);
                parent[key] = stateToStr(cur);
                actionTaken[key] = "Move blank " + dirName[d];
                q.push(next);

                if (next == goal) {
                    found = true;
                    goalState = next;
                    break;
                }
            }
        }
    }

    if (!found) {
        cout << "No solution found (unsolvable configuration).\n";
        return 0;
    }

    // reconstruct
    vector<string> actions;
    string key = stateToStr(goalState);
    while (parent[key] != "") {
        actions.push_back(actionTaken[key]);
        key = parent[key];
    }
    reverse(actions.begin(), actions.end());

    cout << "Solved in " << actions.size() << " moves:\n";
    for (size_t i = 0; i < actions.size(); i++)
        cout << i+1 << ". " << actions[i] << "\n";

    return 0;
}
