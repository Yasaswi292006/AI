/*
    LAB: Problem Solving using AI - State Space Search
    Problem: Water Jug Problem

    Jug A capacity = 4 litres
    Jug B capacity = 3 litres
    Goal: Get exactly 2 litres in the 4-litre jug (Jug A)

    State representation: (a, b) -> amount of water currently in Jug A, Jug B

    Possible operations (production rules) from state (a, b):
        1. Fill Jug A completely      -> (CAP_A, b)
        2. Fill Jug B completely      -> (a, CAP_B)
        3. Empty Jug A                -> (0, b)
        4. Empty Jug B                -> (a, 0)
        5. Pour A -> B until B full or A empty
        6. Pour B -> A until A full or B empty

    We use BFS over the state space (a, b) starting from (0,0) to find the
    SHORTEST sequence of operations that reaches a state where a == 2.

    BFS is appropriate here because every operation has the same "cost" (1
    step), so BFS guarantees the minimum number of steps (uninformed search).
*/

#include <bits/stdc++.h>
using namespace std;

int CAP_A = 4;
int CAP_B = 3;
int GOAL = 2; // exactly 2 litres required in jug A

struct State {
    int a, b;
};

int main() {
    cout << "Water Jug Problem: Jug A capacity = " << CAP_A
         << "L, Jug B capacity = " << CAP_B << "L\n";
    cout << "Goal: Exactly " << GOAL << "L of water in Jug A\n\n";

    queue<State> q;
    map<pair<int,int>, pair<int,int>> parent; // state -> parent state
    map<pair<int,int>, string> actionTaken;   // state -> action used to reach it
    set<pair<int,int>> visited;

    State start = {0, 0};
    q.push(start);
    visited.insert({0, 0});
    parent[{0,0}] = {-1, -1};
    actionTaken[{0,0}] = "START";

    State goalState = {-1, -1};
    bool found = false;

    while (!q.empty() && !found) {
        State cur = q.front(); q.pop();

        if (cur.a == GOAL) {
            goalState = cur;
            found = true;
            break;
        }

        vector<pair<State,string>> next;

        // 1. Fill A
        next.push_back({{CAP_A, cur.b}, "Fill Jug A"});
        // 2. Fill B
        next.push_back({{cur.a, CAP_B}, "Fill Jug B"});
        // 3. Empty A
        next.push_back({{0, cur.b}, "Empty Jug A"});
        // 4. Empty B
        next.push_back({{cur.a, 0}, "Empty Jug B"});
        // 5. Pour A -> B
        {
            int pour = min(cur.a, CAP_B - cur.b);
            next.push_back({{cur.a - pour, cur.b + pour}, "Pour Jug A -> Jug B"});
        }
        // 6. Pour B -> A
        {
            int pour = min(cur.b, CAP_A - cur.a);
            next.push_back({{cur.a + pour, cur.b - pour}, "Pour Jug B -> Jug A"});
        }

        for (auto &pr : next) {
            State ns = pr.first;
            pair<int,int> key = {ns.a, ns.b};
            if (!visited.count(key)) {
                visited.insert(key);
                parent[key] = {cur.a, cur.b};
                actionTaken[key] = pr.second;
                q.push(ns);
            }
        }
    }

    if (!found) {
        cout << "No solution found.\n";
        return 0;
    }

    // Reconstruct path
    vector<pair<pair<int,int>, string>> path;
    pair<int,int> cur = {goalState.a, goalState.b};
    while (cur.first != -1) {
        path.push_back({cur, actionTaken[cur]});
        cur = parent[cur];
    }
    reverse(path.begin(), path.end());

    cout << "Solution found in " << (path.size() - 1) << " steps:\n\n";
    cout << left << setw(8) << "Step" << setw(28) << "Action"
         << "State (Jug A, Jug B)\n";
    cout << string(55, '-') << "\n";
    for (size_t i = 0; i < path.size(); i++) {
        cout << left << setw(8) << i << setw(28) << path[i].second
             << "(" << path[i].first.first << ", " << path[i].first.second << ")\n";
    }

    return 0;
}

/*
Sample Output (one valid optimal solution):
Step 0  START                       (0, 0)
Step 1  Fill Jug A                  (4, 0)
Step 2  Pour Jug A -> Jug B         (1, 3)
Step 3  Empty Jug B                 (1, 0)
Step 4  Pour Jug A -> Jug B         (0, 1)
Step 5  Fill Jug A                  (4, 1)
Step 6  Pour Jug A -> Jug B         (2, 3)
-> Jug A now has exactly 2 litres.
*/
