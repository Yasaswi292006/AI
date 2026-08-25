/*
    BONUS (Common Lab-Test Question): N-Queens Problem using Backtracking
    -------------------------------------------------------------------
    Classic "problem solving using AI" search problem. Place N queens on
    an N x N chessboard such that no two queens attack each other
    (same row, column, or diagonal).

    Backtracking = DFS over the state space of partial placements, with
    pruning: as soon as a placement is found unsafe, that branch is cut.
*/

#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> board; // board[row] = column of queen in that row
int solutionCount = 0;

bool isSafe(int row, int col) {
    for (int r = 0; r < row; r++) {
        int c = board[r];
        if (c == col) return false;                      // same column
        if (abs(c - col) == abs(r - row)) return false;   // same diagonal
    }
    return true;
}

void printSolution() {
    solutionCount++;
    cout << "Solution " << solutionCount << ":\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++)
            cout << (board[r] == c ? "Q " : ". ");
        cout << "\n";
    }
    cout << "\n";
}

void solve(int row, bool printAll) {
    if (row == N) {
        printSolution();
        return;
    }
    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solve(row + 1, printAll);
            if (!printAll && solutionCount > 0) return; // stop after first solution
            board[row] = -1;
        }
    }
}

int main() {
    cout << "Enter N (board size / number of queens): ";
    cin >> N;

    board.assign(N, -1);

    cout << "\nFinding solutions for " << N << "-Queens...\n\n";
    solve(0, true); // set to false to only find first solution

    cout << "Total solutions found: " << solutionCount << "\n";
    return 0;
}
