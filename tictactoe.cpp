#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

const int SIZE = 3;

// Fill every square with a space.
void clearBoard(char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            board[r][c] = ' ';
}

// Print the board with row and column numbers (1 to 3).
void printBoard(const char board[SIZE][SIZE]) {
    std::cout << "\n    1   2   3\n";
    for (int r = 0; r < SIZE; r++) {
        std::cout << r + 1 << "   ";
        for (int c = 0; c < SIZE; c++) {
            std::cout << board[r][c];
            if (c < SIZE - 1) std::cout << " | ";
        }
        std::cout << '\n';
        if (r < SIZE - 1) std::cout << "   ---+---+---\n";
    }
    std::cout << '\n';
}

// Read one line; exit cleanly if the input stream is closed.
std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Goodbye!\n";
        std::exit(0);
    }
    return line;
}

// Keep asking until the player enters a legal move, then place it.
void makeMove(char board[SIZE][SIZE], char player) {
    while (true) {
        std::cout << "Player " << player << ", enter row and column: ";
        std::istringstream input(readLine());
        int row, col;
        std::string extra;

        if (!(input >> row >> col) || (input >> extra)) {
            std::cout << "Invalid input. Type two numbers, e.g. 2 3\n";
        } else if (row < 1 || row > SIZE || col < 1 || col > SIZE) {
            std::cout << "Outside the board. Use numbers 1 to 3.\n";
        } else if (board[row - 1][col - 1] != ' ') {
            std::cout << "That square is taken. Try again.\n";
        } else {
            board[row - 1][col - 1] = player;
            return;
        }
    }
}

// Check all rows, columns and both diagonals.
bool hasWon(const char board[SIZE][SIZE], char p) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;
    return false;
}

// Play one game. Returns 'X', 'O', or 'D' for a draw.
char playGame() {
    char board[SIZE][SIZE];
    clearBoard(board);
    char player = 'X';

    printBoard(board);
    for (int moves = 1; moves <= SIZE * SIZE; moves++) {
        makeMove(board, player);
        printBoard(board);

        // Win is checked first, so a winning 9th move is not called a draw.
        if (hasWon(board, player)) {
            std::cout << "Player " << player << " wins!\n";
            return player;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
    std::cout << "It's a draw!\n";
    return 'D';
}

bool playAgain() {
    while (true) {
        std::cout << "Play again? (y/n): ";
        std::string answer = readLine();
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please type y or n.\n";
    }
}

int main() {
    int xWins = 0, oWins = 0, draws = 0;
    std::cout << "=== Tic-Tac-Toe ===\n";

    do {
        char result = playGame();
        if (result == 'X') xWins++;
        else if (result == 'O') oWins++;
        else draws++;

        std::cout << "Score - X: " << xWins << "  O: " << oWins
                  << "  Draws: " << draws << '\n';
    } while (playAgain());

    std::cout << "Thanks for playing!\n";
    return 0;
}
