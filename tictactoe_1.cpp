#include <iostream>
#include <array>
#include <limits>
#include <climits>
#include <string>
using namespace std;

// Board: 9 cells, 0=empty, 1=X, 2=O
array<int, 9> board;
int scores[3] = {0, 0, 0}; // index 1=X, 2=O

void resetBoard() {
    board.fill(0);
}

void displayBoard() {
    cout << "\n";
    string symbols[] = {" ", "X", "O"};
    for (int i = 0; i < 9; i++) {
        if (board[i] == 0)
            cout << " " << (i + 1) << " ";
        else
            cout << " " << symbols[board[i]] << " ";
        if ((i + 1) % 3 == 0) {
            if (i < 8) cout << "\n---+---+---\n";
        } else {
            cout << "|";
        }
    }
    cout << "\n\n";
}

// Returns 1 if X wins, 2 if O wins, 3 if draw, 0 if game ongoing
int checkWin() {
    int winPatterns[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // cols
        {0,4,8},{2,4,6}          // diagonals
    };
    for (auto& p : winPatterns) {
        if (board[p[0]] != 0 &&
            board[p[0]] == board[p[1]] &&
            board[p[1]] == board[p[2]])
            return board[p[0]];
    }
    for (int i = 0; i < 9; i++)
        if (board[i] == 0) return 0;
    return 3; // draw
}

int minimax(bool isMax) {
    int result = checkWin();
    if (result == 2) return 10;
    if (result == 1) return -10;
    if (result == 3) return 0;

    if (isMax) {
        int best = INT_MIN;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 2;
                best = max(best, minimax(false));
                board[i] = 0;
            }
        }
        return best;
    } else {
        int best = INT_MAX;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 1;
                best = min(best, minimax(true));
                board[i] = 0;
            }
        }
        return best;
    }
}

int aiMove() {
    int best = INT_MIN, pick = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) {
            board[i] = 2;
            int score = minimax(false);
            board[i] = 0;
            if (score > best) { best = score; pick = i; }
        }
    }
    return pick;
}

void playGame(bool vsAI) {
    resetBoard();
    int current = 1; // 1=X, 2=O
    string names[] = {"", "Player X", vsAI ? "Computer (O)" : "Player O"};

    while (true) {
        displayBoard();
        int move;

        if (vsAI && current == 2) {
            cout << "Computer is thinking...\n";
            move = aiMove();
            cout << "Computer plays at position " << (move + 1) << "\n";
        } else {
            cout << names[current] << ", enter position (1-9): ";
            cin >> move;
            move--;
            if (cin.fail() || move < 0 || move > 8 || board[move] != 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid move! Try again.\n";
                continue;
            }
        }

        board[move] = current;
        int result = checkWin();

        if (result != 0) {
            displayBoard();
            if (result == 3) {
                cout << "========== It's a Draw! ==========\n";
            } else {
                cout << "========== " << names[result] << " Wins! ==========\n";
                scores[result]++;
            }
            cout << "\nScoreboard:\n";
            cout << "  Player X : " << scores[1] << "\n";
            cout << "  Player O : " << scores[2] << "\n";
            return;
        }

        current = (current == 1) ? 2 : 1;
    }
}

int main() {
    cout << "================================\n";
    cout << "       TIC TAC TOE GAME         \n";
    cout << "================================\n";

    int mode;
    cout << "\nSelect mode:\n";
    cout << "  1. Two Players\n";
    cout << "  2. vs Computer (AI)\n";
    cout << "Choice: ";
    cin >> mode;
    bool vsAI = (mode == 2);

    cout << "\nHow to play: Enter a number (1-9) to place your mark.\n";
    cout << "Board positions:\n";
    cout << " 1 | 2 | 3 \n";
    cout << "---+---+---\n";
    cout << " 4 | 5 | 6 \n";
    cout << "---+---+---\n";
    cout << " 7 | 8 | 9 \n\n";

    while (true) {
        playGame(vsAI);
        cout << "\nPlay again? (y/n): ";
        char ch;
        cin >> ch;
        if (ch != 'y' && ch != 'Y') {
            cout << "\nFinal Scores:\n";
            cout << "  Player X : " << scores[1] << "\n";
            cout << "  Player O : " << scores[2] << "\n";
            cout << "\nThanks for playing! Goodbye.\n";
            break;
        }
    }

    return 0;
}
