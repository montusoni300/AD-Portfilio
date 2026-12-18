// Tic-Tac-Toe (2 players) - 2D arrays, functions, game loop
#include <iostream>
using namespace std;

char board[3][3];

void reset() {
    char c = '1';
    for (auto& row : board)
        for (auto& cell : row) cell = c++;
}

void draw() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool place(int pos, char player) {
    if (pos < 1 || pos > 9) return false;
    char& cell = board[(pos - 1) / 3][(pos - 1) % 3];
    if (cell == 'X' || cell == 'O') return false;
    cell = player;
    return true;
}

bool wins(char p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    return (board[0][0] == p && board[1][1] == p && board[2][2] == p) ||
           (board[0][2] == p && board[1][1] == p && board[2][0] == p);
}

int main() {
    reset();
    char player = 'X';
    for (int turn = 0; turn < 9; turn++) {
        draw();
        int pos;
        cout << "Player " << player << ", choose a cell (1-9): ";
        if (!(cin >> pos)) return 0;
        if (!place(pos, player)) {
            cout << "Invalid move, try again.\n";
            turn--;
            continue;
        }
        if (wins(player)) {
            draw();
            cout << "Player " << player << " wins!\n";
            return 0;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
    draw();
    cout << "It's a draw!\n";
    return 0;
}
