#include "board.h"
#include <iostream>
#include <stack>
#include <ctime>
#include <string>

using namespace std;

#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define CYAN   "\033[96m"
#define GREEN  "\033[92m"
#define RED    "\033[91m"
#define YELLOW "\033[93m"

class Game {
private:
    Board board;
    stack<Board> undoHistory;
    int undosLeft = 3, hintsLeft = 2;
    bool gameOver = false;
    time_t startTime;

    void showMenu() const {
        cout << CYAN
             << "  +--------------------------------------------------+\n"
             << "  |  " << BOLD << "r row col" << RESET << CYAN << " : Reveal    |  "
             << BOLD << "f row col" << RESET << CYAN << " : Flag/Unflag  |\n"
             << "  |  " << BOLD << "u" << RESET << CYAN << " : Undo (" << undosLeft << " left)   |  "
             << BOLD << "?" << RESET << CYAN << " : Hint (" << hintsLeft << " left)       |\n"
             << "  |  " << BOLD << "b" << RESET << CYAN << " : BFS vs DFS Bench |  "
             << BOLD << "n" << RESET << CYAN << " : New   |  "
             << BOLD << "q" << RESET << CYAN << " : Quit    |\n"
             << "  +--------------------------------------------------+\n" << RESET;
    }

    void doUndo() {
        if (undosLeft <= 0 || undoHistory.empty()) {
            cout << RED << "  [!] Cannot undo! (Max 3 undos per game)\n" << RESET; return;
        }
        board = undoHistory.top();
        undoHistory.pop();
        undosLeft--;
        cout << YELLOW << "  [<-] Move undone! Undos left: " << undosLeft << "\n" << RESET;
        board.display();
    }

    void doHint() {
        if (hintsLeft <= 0) { cout << RED << "  [!] No hints remaining!\n" << RESET; return; }
        pair<int, int> cell = board.findHintCell();
        if (cell.first == -1) { cout << YELLOW << "  [!] No safe cells left!\n" << RESET; return; }
        hintsLeft--;
        cout << GREEN << "  [?] Safe Hint (" << hintsLeft << " left): Try row "
             << cell.first + 1 << ", col " << cell.second + 1 << "\n" << RESET;
    }

    void doBenchmark() const {
        Board testBoard;
        pair<int, int> cell = testBoard.findHintCell();
        if (cell.first == -1) return;
        Board b1 = testBoard, b2 = testBoard;
        clock_t t1 = clock(); b1.revealBFS(cell.first, cell.second);
        clock_t t2 = clock(); b2.revealDFS(cell.first, cell.second);
        clock_t t3 = clock();
        cout << CYAN << "  [Benchmark] BFS (Queue): " << double(t2 - t1) / CLOCKS_PER_SEC * 1e6
             << " us  |  DFS (Stack): " << double(t3 - t2) / CLOCKS_PER_SEC * 1e6 << " us\n" << RESET;
    }

public:
    Game() { startTime = time(0); }

    void start() {
        cout << BOLD << CYAN
             << "\n  ====================================================\n"
             << "             MINESWEEPER  (9x9  |  10 MINES)          \n"
             << "  ====================================================\n" << RESET;
        showMenu();
        board.display();
        string cmd;
        while (!gameOver) {
            int seconds = (int)difftime(time(0), startTime);
            cout << BOLD << "  [" << seconds << "s | Undos:" << undosLeft
                 << " | Hints:" << hintsLeft << "] > " << RESET;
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
                cout << GREEN << "  [*] New board generated!\n" << RESET;
                board.display(); continue;
            }
            if (cmd == "r" || cmd == "R" || cmd == "f" || cmd == "F") {
                int r, c;
                if (!(cin >> r >> c)) { cin.clear(); cin.ignore(1000, '\n'); cout << RED << "  [!] Invalid format!\n" << RESET; continue; }
                r--; c--;
                if (r < 0 || r >= board.getRows() || c < 0 || c >= board.getCols()) {
                    cout << RED << "  [!] Row and column must be between 1 and 9.\n" << RESET; continue;
                }
                if (cmd == "f" || cmd == "F") {
                    if (!board.isCovered(r, c) && !board.isFlagged(r, c)) { cout << YELLOW << "  [!] Covered cells only.\n" << RESET; continue; }
                    undoHistory.push(board); board.toggleFlag(r, c); board.display();
                } else {
                    if (!board.isCovered(r, c)) { cout << YELLOW << "  [!] Cell already open or flagged.\n" << RESET; continue; }
                    undoHistory.push(board);
                    if (board.revealBFS(r, c)) {
                        gameOver = true;
                        cout << BOLD << RED << "\n  [X] BOOM! You hit a mine in " << seconds << "s. GAME OVER!\n" << RESET;
                        board.display(true);
                    } else if (board.checkWin()) {
                        gameOver = true;
                        cout << BOLD << GREEN << "\n  [*] CONGRATULATIONS! You cleared the board in " << seconds << "s!\n" << RESET;
                        board.display(true);
                    } else board.display();
                }
            } else cout << RED << "  [!] Unknown command! Type 'h' for help.\n" << RESET;
        }
    }
};

int runGame() { Game myGame; myGame.start(); return 0; }