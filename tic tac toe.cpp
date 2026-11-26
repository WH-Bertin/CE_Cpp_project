#include <iostream>
#include <cstdlib>

using namespace std;

// 3x3 game board
char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// Function to display the board
void displayBoard() {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << "\n";
    cout << "\n";
}

// Function to check if a player has won
bool checkWin() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;

    return false;
}

// Function to place marker 'X' or 'O' based on chosen slot number (1-9)
bool placeMarker(int slot, char marker) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    // Check if slot is valid and not already taken
    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = marker;
        return true;
    } else {
        return false;
    }
}

int main() {
    cout << "=============================\n";
    cout << "   TIC-TAC-TOE (2 PLAYERS)   \n";
    cout << "=============================\n";

    char currentMarker = 'X';
    int currentPlayer = 1;
    int movesCount = 0;
    bool gameWon = false;

    while (movesCount < 9 && !gameWon) {
        displayBoard();
        cout << "Player " << currentPlayer << " (" << currentMarker << "), enter a position (1-9): ";
        int slot;
        cin >> slot;

        // Input check for numbers outside 1-9
        if (slot < 1 || slot > 9) {
            cout << "Invalid position! Choose between 1 and 9.\n";
            continue;
        }

        // Try placing the marker
        if (!placeMarker(slot, currentMarker)) {
            cout << "That spot is already taken! Try another one.\n";
            continue;
        }

        movesCount++;
        gameWon = checkWin();

        // Switch turn if nobody won yet
        if (!gameWon) {
            if (currentPlayer == 1) {
                currentPlayer = 2;
                currentMarker = 'O';
            } else {
                currentPlayer = 1;
                currentMarker = 'X';
            }
        }
    }

    displayBoard();

    if (gameWon) {
        cout << "Congratulations! Player " << currentPlayer << " wins!\n";
    } else {
        cout << "It's a draw!\n";
    }

    return 0;
}
