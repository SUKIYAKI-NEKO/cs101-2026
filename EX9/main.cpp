#include <iostream>
#include <sstream>
#include <string>

class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;

    void initializeBoard() {
        char position = '1';

        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                board[row][col] = position++;
            }
        }
    }

    bool checkWin() const {
        for (int i = 0; i < 3; ++i) {

            if (board[i][0] == currentPlayer &&
                board[i][1] == currentPlayer &&
                board[i][2] == currentPlayer) {
                return true;
            }

            if (board[0][i] == currentPlayer &&
                board[1][i] == currentPlayer &&
                board[2][i] == currentPlayer) {
                return true;
            }
        }

        if (board[0][0] == currentPlayer &&
            board[1][1] == currentPlayer &&
            board[2][2] == currentPlayer) {
            return true;
        }

        if (board[0][2] == currentPlayer &&
            board[1][1] == currentPlayer &&
            board[2][0] == currentPlayer) {
            return true;
        }

        return false;
    }

    bool checkDraw() const {
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                if (board[row][col] != 'X' &&
                    board[row][col] != 'O') {
                    return false;
                }
            }
        }

        return true;
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

public:
    TicTacToe() : currentPlayer('X') {
        initializeBoard();
    }

    void displayBoard() const {
        std::cout << "\n     Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "   Player 1 (X)  -  Player 2 (O)\n\n";

        for (int row = 0; row < 3; ++row) {
            std::cout << "       ";

            for (int col = 0; col < 3; ++col) {
                std::cout << board[row][col];

                if (col < 2) {
                    std::cout << "  |  ";
                }
            }

            std::cout << '\n';

            if (row < 2) {
                std::cout << "     -----+-----+-----\n";
            }
        }

        std::cout << '\n';
    }

    bool makeMove(int position) {
        if (position < 1 || position > 9) {
            return false;
        }

        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {
            return false;
        }

        board[row][col] = currentPlayer;
        return true;
    }

    void play() {
        while (true) {
            displayBoard();

            std::cout << "Player "
                      << (currentPlayer == 'X' ? 1 : 2)
                      << ", 請輸入 [1~9] 的數字: ";

            std::string input;
            std::getline(std::cin, input);

            std::stringstream inputStream(input);

            int position;
            char extraCharacter;

            if (!(inputStream >> position) ||
                (inputStream >> extraCharacter)) {
                std::cout << "輸入錯誤，請輸入 1~9 的數字。\n";
                continue;
            }

            if (!makeMove(position)) {
                std::cout << "位置無效或已被使用，請重新輸入。\n";
                continue;
            }

            if (checkWin()) {
                displayBoard();

                std::cout << "==> Player "
                          << (currentPlayer == 'X' ? 1 : 2)
                          << " win!\n";
                break;
            }

            if (checkDraw()) {
                displayBoard();
                std::cout << "==> Game draw!\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
