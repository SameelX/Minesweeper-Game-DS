#include "board.h"
#include <iostream>
#include <stack>
#include <ctime>
#include <string>

using namespace std;

class Game {
private:
    Board board;
    stack<Board> undoHistory;
    int undosLeft = 3, hintsLeft = 2;
    bool gameOver = false;
    time_t startTime;

    void showMenu() const {
        cout << "\nCommands: r row col | f row col | u (undo:" << undosLeft
             << ") | ? (hint:" << hintsLeft << ") | b (bench) | n (new) | h | q\n\n";
    }

    void doUndo() {
        if (undosLeft <= 0 || undoHistory.empty()) {
            cout << "Cannot undo! (Max 3 undos per game)\n"; return;
        }
        board = undoHistory.top();
        undoHistory.pop();
        undosLeft--;
        cout << "Move undone! Undos remaining: " << undosLeft << "\n";
        board.display();
    }

    void doHint() {
        if (hintsLeft <= 0) { cout << "No hints remaining!\n"; return; }
        pair<int, int> cell = board.findHintCell();
        if (cell.first == -1) { cout << "No safe cells left!\n"; return; }
        hintsLeft--;
        cout << "Hint (" << hintsLeft << " left): Try row " << cell.first + 1 << ", col " << cell.second + 1 << "\n";
    }

    void doBenchmark() const {
        Board testBoard;
        pair<int, int> cell = testBoard.findHintCell();
        if (cell.first == -1) return;
        Board b1 = testBoard, b2 = testBoard;
        clock_t t1 = clock(); b1.revealBFS(cell.first, cell.second);
        clock_t t2 = clock(); b2.revealDFS(cell.first, cell.second);
        clock_t t3 = clock();
        cout << "Benchmark -> BFS (Queue): " << double(t2 - t1) / CLOCKS_PER_SEC * 1e6 << " us | "
             << "DFS (Stack): " << double(t3 - t2) / CLOCKS_PER_SEC * 1e6 << " us\n";
    }

public:
    Game() { startTime = time(0); }

    void start() {
        cout << "=== WELCOME TO MINESWEEPER (9x9) ===\n";
        showMenu();
        board.display();
        string cmd;
        while (!gameOver) {
            int seconds = (int)difftime(time(0), startTime);
            cout << "[" << seconds << "s] Enter command: ";
            if (!(cin >> cmd)) break;
            if (cmd == "q" || cmd == "Q") break;
            if (cmd == "h" || cmd == "H") { showMenu(); continue; }
            if (cmd == "u" || cmd == "U") { doUndo(); continue; }
            if (cmd == "?") { doHint(); continue; }
            if (cmd == "b" || cmd == "B") { doBenchmark(); continue; }
            if (cmd == "n" || cmd == "N") {
                board.setupBoard();
                while (!undoHistory.empty()) undoHistory.pop();
                undosLeft = 3; hintsLeft = 2; startTime = time(0);
                board.display(); continue;
            }
            if (cmd == "r" || cmd == "R" || cmd == "f" || cmd == "F") {
                int r, c;
                if (!(cin >> r >> c)) { cin.clear(); cin.ignore(1000, '\n'); cout << "Invalid format!\n"; continue; }
                r--; c--;
                if (r < 0 || r >= board.getRows() || c < 0 || c >= board.getCols()) {
                    cout << "Row and column must be between 1 and 9.\n"; continue;
                }
                if (cmd == "f" || cmd == "F") {
                    if (!board.isCovered(r, c) && !board.isFlagged(r, c)) { cout << "Covered cells only.\n"; continue; }
                    undoHistory.push(board); board.toggleFlag(r, c); board.display();
                } else {
                    if (!board.isCovered(r, c)) { cout << "Cell already open or flagged.\n"; continue; }
                    undoHistory.push(board);
                    if (board.revealBFS(r, c)) {
                        gameOver = true; cout << "\nBOOM! Hit a mine in " << seconds << "s. Game Over!\n";
                        board.display(true);
                    } else if (board.checkWin()) {
                        gameOver = true; cout << "\nCONGRATULATIONS! Won in " << seconds << "s!\n";
                        board.display(true);
                    } else board.display();
                }
            } else cout << "Unknown command! Type 'h' for help.\n";
        }
    }
};

int runGame() { Game myGame; myGame.start(); return 0; }