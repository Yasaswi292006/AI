/*
    LAB: Problem Solving using AI - Traditional Programming
    Problem: Tic-Tac-Toe using an input matrix

    Approach:
    ---------
    The 3x3 board is taken as input from the user (or hardcoded for testing).
    We check all 8 possible winning combinations (3 rows, 3 columns, 2 diagonals)
    to determine if 'X' or 'O' has won, or if the game is a draw, or still in progress.

    This is "traditional programming" (not search/agent based) because the
    winner-check logic is a fixed, direct evaluation of the board -- there is
    no exploration of a state space.

    Time Complexity:
    -----------------
    The board size is fixed at 3x3, so checking all rows, columns and
    diagonals takes a CONSTANT number of comparisons (8 lines x 3 cells = 24
    checks) regardless of board content.
        => Time Complexity: O(1)  (since N = 3 is fixed)

    If generalized to an N x N board with the standard "N in a row" win
    condition, checking all rows, columns and 2 diagonals would take:
        Rows + Columns + Diagonals = N*N + N*N + 2*N  =>  O(N^2)
    So for a general N x N board, Time Complexity = O(N^2).

    Space Complexity: O(1) extra space (besides the board itself).
*/

#include <bits/stdc++.h>
using namespace std;

const int N = 3;

// Returns 'X' or 'O' if that player has won, ' ' if no winner yet
char checkWinner(vector<vector<char>> &board) {
    // Check rows
    for (int i = 0; i < N; i++) {
        if (board[i][0] != '_' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    }
    // Check columns
    for (int j = 0; j < N; j++) {
        if (board[0][j] != '_' && board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return board[0][j];
    }
    // Check diagonals
    if (board[0][0] != '_' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != '_' && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' '; // no winner yet
}

bool isBoardFull(vector<vector<char>> &board) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] == '_')
                return false;
    return true;
}

void printBoard(vector<vector<char>> &board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << board[i][j];
            if (j < N - 1) cout << " | ";
        }
        cout << "\n";
        if (i < N - 1) cout << "---------\n";
    }
}

int main() {
    vector<vector<char>> board(N, vector<char>(N));

    cout << "Enter the 3x3 Tic-Tac-Toe board.\n";
    cout << "Use 'X' for player 1, 'O' for player 2, and '_' for an empty cell.\n";
    cout << "Enter row by row (space separated):\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> board[i][j];
        }
    }

    cout << "\nBoard entered:\n";
    printBoard(board);

    char winner = checkWinner(board);

    cout << "\nResult: ";
    if (winner == 'X' || winner == 'O') {
        cout << "Player '" << winner << "' wins!\n";
    } else if (isBoardFull(board)) {
        cout << "The game is a DRAW.\n";
    } else {
        cout << "No winner yet. Game still in progress.\n";
    }

    cout << "\n[Time Complexity of winner-check: O(1) for fixed 3x3 board, "
            "O(N^2) if generalized to N x N]\n";

    return 0;
}

/*
Sample Input:
X O X
O X O
X _ O

Sample Output:
Player 'X' wins!
*/
