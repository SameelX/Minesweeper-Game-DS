#include "board.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <stack>

// ANSI color codes for modern Windows Terminal / VS Code Terminal
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define GRAY    "\033[90m"
#define BLUE    "\033[94m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define YELLOW  "\033[93m"
#define MAGENTA "\033[95m"
#define CYAN    "\033[96m"

Board::Board(int r, int c, int mines) {
    rows = r; cols = c; totalMines = mines;
    srand(time(0));
    setupBoard();
}

bool Board::isValid(int r, int c) const {
    return (r >= 0 && r < rows && c >= 0 && c < cols);
}

void Board::setupBoard() {
    flagCount = 0;
    hiddenGrid.assign(rows, vector<int>(cols, 0));
    displayGrid.assign(rows, vector<char>(cols, '#'));
    int placed = 0;
    while (placed < totalMines) {
        int r = rand() % rows, c = rand() % cols;
        if (hiddenGrid[r][c] != -1) { hiddenGrid[r][c] = -1; placed++; }
    }
    countAdjacentMines();
}

void Board::countAdjacentMines() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (hiddenGrid[r][c] == -1) continue;
            int mines = 0;
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++)
                    if ((dr != 0 || dc != 0) && isValid(r + dr, c + dc) && hiddenGrid[r + dr][c + dc] == -1)
                        mines++;
            hiddenGrid[r][c] = mines;
        }
    }
}

void Board::display(bool revealAll) const {
    cout << "\n  " << BOLD << CYAN << "Mines Left: " << getMinesLeft() << RESET << "\n";
    cout << "      " << BOLD;
    for (int c = 0; c < cols; c++) cout << c + 1 << " ";
    cout << RESET << "\n    +-------------------+\n";

    for (int r = 0; r < rows; r++) {
        cout << "  " << BOLD << r + 1 << RESET << " | ";
        for (int c = 0; c < cols; c++) {
            char cell = displayGrid[r][c];
            if (revealAll && hiddenGrid[r][c] == -1) cell = '*';
            else if (revealAll && cell == '#') cell = (hiddenGrid[r][c] == 0) ? '.' : ('0' + hiddenGrid[r][c]);

            if (cell == '#')      cout << GRAY << "# " << RESET;
            else if (cell == '.') cout << GRAY << ". " << RESET;
            else if (cell == 'F') cout << BOLD << YELLOW << "F " << RESET;
            else if (cell == '*') cout << BOLD << RED << "* " << RESET;
            else if (cell == '1') cout << BOLD << BLUE << "1 " << RESET;
            else if (cell == '2') cout << BOLD << GREEN << "2 " << RESET;
            else if (cell == '3') cout << BOLD << RED << "3 " << RESET;
            else                  cout << BOLD << MAGENTA << cell << " " << RESET;
        }
        cout << "|\n";
    }
    cout << "    +-------------------+\n\n";
}

bool Board::revealBFS(int r, int c) {
    if (!isValid(r, c) || displayGrid[r][c] != '#') return false;
    if (hiddenGrid[r][c] == -1) { displayGrid[r][c] = '*'; return true; }
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    queue<pair<int, int>> q;
    q.push(make_pair(r, c));
    visited[r][c] = true;
    while (!q.empty()) {
        pair<int, int> curr = q.front(); q.pop();
        int cr = curr.first, cc = curr.second;
        int val = hiddenGrid[cr][cc];
        displayGrid[cr][cc] = (val == 0) ? '.' : ('0' + val);
        if (val == 0) {
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = cr + dr, nc = cc + dc;
                    if (isValid(nr, nc) && !visited[nr][nc] && displayGrid[nr][nc] == '#') {
                        visited[nr][nc] = true;
                        q.push(make_pair(nr, nc));
                    }
                }
        }
    }
    return false;
}

bool Board::revealDFS(int r, int c) {
    if (!isValid(r, c) || displayGrid[r][c] != '#') return false;
    if (hiddenGrid[r][c] == -1) { displayGrid[r][c] = '*'; return true; }
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    stack<pair<int, int>> s;
    s.push(make_pair(r, c));
    visited[r][c] = true;
    while (!s.empty()) {
        pair<int, int> curr = s.top(); s.pop();
        int cr = curr.first, cc = curr.second;
        int val = hiddenGrid[cr][cc];
        displayGrid[cr][cc] = (val == 0) ? '.' : ('0' + val);
        if (val == 0) {
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = cr + dr, nc = cc + dc;
                    if (isValid(nr, nc) && !visited[nr][nc] && displayGrid[nr][nc] == '#') {
                        visited[nr][nc] = true;
                        s.push(make_pair(nr, nc));
                    }
                }
        }
    }
    return false;
}

bool Board::toggleFlag(int r, int c) {
    if (!isValid(r, c)) return false;
    if (displayGrid[r][c] == '#') { displayGrid[r][c] = 'F'; flagCount++; return true; }
    if (displayGrid[r][c] == 'F') { displayGrid[r][c] = '#'; flagCount--; return true; }
    return false;
}

bool Board::checkWin() const {
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (hiddenGrid[r][c] != -1 && displayGrid[r][c] == '#') return false;
    return true;
}

pair<int, int> Board::findHintCell() const {
    pair<int, int> safe = make_pair(-1, -1);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (displayGrid[r][c] == '#' && hiddenGrid[r][c] != -1) {
                if (hiddenGrid[r][c] == 0) return make_pair(r, c);
                if (safe.first == -1) safe = make_pair(r, c);
            }
    return safe;
}