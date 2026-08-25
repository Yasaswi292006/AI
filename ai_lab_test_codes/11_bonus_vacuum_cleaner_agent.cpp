/*
    BONUS (Common Lab-Test Question): Vacuum Cleaner World
    ---------------------------------------------------------
    The textbook / classic introductory example of a Simple Reflex Agent
    (Russell & Norvig). Two rooms, A and B. The agent perceives its
    current location and whether it is dirty, and acts using simple
    condition-action rules:

        If dirty          -> Suck
        If in A and clean -> Move Right (to B)
        If in B and clean -> Move Left (to A)

    This is often asked as a warm-up / conceptual question before the
    grid-based cleaning robot problem.
*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    // status: 0 = clean, 1 = dirty
    map<string,int> env = {{"A", 1}, {"B", 1}};
    string location = "A";

    cout << "Initial environment: A=" << (env["A"] ? "Dirty" : "Clean")
         << ", B=" << (env["B"] ? "Dirty" : "Clean") << "\n";
    cout << "Agent starts at: " << location << "\n\n";

    int steps = 0;
    int maxSteps = 10; // safety cap

    while ((env["A"] == 1 || env["B"] == 1) && steps < maxSteps) {
        steps++;
        cout << "Step " << steps << ": Agent at " << location
             << ", Percept = " << (env[location] ? "Dirty" : "Clean") << " -> ";

        if (env[location] == 1) {
            cout << "Action: SUCK\n";
            env[location] = 0;
        } else if (location == "A") {
            cout << "Action: MOVE RIGHT\n";
            location = "B";
        } else {
            cout << "Action: MOVE LEFT\n";
            location = "A";
        }
    }

    cout << "\nFinal environment: A=" << (env["A"] ? "Dirty" : "Clean")
         << ", B=" << (env["B"] ? "Dirty" : "Clean") << "\n";
    cout << "Total actions taken: " << steps << "\n";

    return 0;
}
