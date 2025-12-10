#include <iostream>
using namespace std;

// Function prototypes
void displayBoard(char board[3][3]);
bool checkWin(char board[3][3], char player);
bool checkDraw(char board[3][3]);
void playerMove(char board[3][3], char player);

int main() {
    char board[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
    char currentPlayer = 'X';
    bool gameOver = false;

    cout << "=== Tic Tac Toe ===\n";

    while (!gameOver) {
        displayBoard(board);
        playerMove(board, currentPlayer);

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "Player " << currentPlayer << " wins! 🎉\n";
            gameOver = true;
        } else if (checkDraw(board)) {
            displayBoard(board);
            cout << "It's a draw! 🤝\n";
            gameOver = true;
        } else {
            // Switch player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}

// Function to display the current board
void displayBoard(char board[3][3]) {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Function to handle a player's move
void playerMove(char board[3][3], char player) {
    int choice;
    bool validMove = false;

    while (!validMove) {
        cout << "Player " << player << ", enter your move (1-9): ";
        cin >> choice;

        if(cin.fail() || choice < 1 || choice > 9) {
            cin.clear(); // Clear error
            cin.ignore(1000, '\n'); // Ignore invalid input
            cout << "Invalid input! Try again.\n";
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = player;
            validMove = true;
        } else {
            cout << "Spot already taken! Choose another.\n";
        }
    }
}

// Function to check for a win
bool checkWin(char board[3][3], char player) {
    // Check rows and columns
    for(int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

// Function to check for a draw
bool checkDraw(char board[3][3]) {
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}
