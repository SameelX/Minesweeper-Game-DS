#include "board.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <stack>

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
    cout << "\nMines Left: " << getMinesLeft() << "\n    ";
    for (int c = 0; c < cols; c++) cout << c + 1 << " ";
    cout << "\n   -------------------\n";
    for (int r = 0; r < rows; r++) {
        cout << " " << r + 1 << " | ";
        for (int c = 0; c < cols; c++) {
            char cell = displayGrid[r][c];
            if (revealAll && hiddenGrid[r][c] == -1) cell = '*';
            else if (revealAll && cell == '#') cell = (hiddenGrid[r][c] == 0) ? '.' : ('0' + hiddenGrid[r][c]);
            cout << cell << " ";
        }
        cout << "\n";
    }
    cout << "\n";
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