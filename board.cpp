#include "board.h"

#include <iostream>
#include <random>
#include <algorithm>
#include <queue>
#include <stack>

Board::Board(int rowCount, int colCount, int mines)
    : rows(rowCount), cols(colCount), mineCount(mines) {
    reset();
}

bool Board::inside(int row, int col) const {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

void Board::reset() {
    hiddenBoard.assign(rows, std::vector<int>(cols, 0));
    displayBoard.assign(rows, std::vector<char>(cols, '#'));

    std::vector<int> positions(rows * cols);
    for (int i = 0; i < rows * cols; ++i) {
        positions[i] = i;
    }

    std::random_device rd;
    std::mt19937 generator(rd());
    std::shuffle(positions.begin(), positions.end(), generator);

    const int safeMineCount = std::min(mineCount, rows * cols);
    for (int i = 0; i < safeMineCount; ++i) {
        int position = positions[i];
        hiddenBoard[position / cols][position % cols] = -1;
    }

    calculateNumbers();
}

void Board::calculateNumbers() {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (hiddenBoard[row][col] == -1) {
                continue;
            }

            int count = 0;
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    int nr = row + dr;
                    int nc = col + dc;
                    if (inside(nr, nc) && hiddenBoard[nr][nc] == -1) {
                        ++count;
                    }
                }
            }
            hiddenBoard[row][col] = count;
        }
    }
}

void Board::print(bool revealAll) const {
    std::cout << "\n    ";
    for (int col = 0; col < cols; ++col) {
        std::cout << col + 1 << ' ';
    }
    std::cout << "\n   ";
    for (int col = 0; col < cols; ++col) {
        std::cout << "--";
    }
    std::cout << "-\n";

    for (int row = 0; row < rows; ++row) {
        std::cout << (row + 1 < 10 ? " " : "") << row + 1 << " | ";
        for (int col = 0; col < cols; ++col) {
            char shown = displayBoard[row][col];
            if (revealAll && hiddenBoard[row][col] == -1) {
                shown = '*';
            } else if (revealAll && shown == '#') {
                shown = hiddenBoard[row][col] == 0
                    ? '.' : static_cast<char>('0' + hiddenBoard[row][col]);
            }
            std::cout << shown << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

bool Board::revealBFS(int row, int col) {
    if (!inside(row, col) || displayBoard[row][col] == 'F' ||
        displayBoard[row][col] != '#') {
        return false;
    }

    if (hiddenBoard[row][col] == -1) {
        displayBoard[row][col] = '*';
        return true;
    }

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<std::pair<int, int>> pending;
    pending.push({row, col});

    // BFS: process cells in first-in, first-out order.
    while (!pending.empty()) {
        auto current = pending.front();
        pending.pop();
        int r = current.first;
        int c = current.second;

        if (!inside(r, c) || visited[r][c] || displayBoard[r][c] == 'F' ||
            displayBoard[r][c] != '#') {
            continue;
        }

        visited[r][c] = true;
        int value = hiddenBoard[r][c];
        displayBoard[r][c] = (value == 0) ? '.' : static_cast<char>('0' + value);

        if (value == 0) {
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    int nr = r + dr;
                    int nc = c + dc;
                    if (inside(nr, nc) && !visited[nr][nc] &&
                        displayBoard[nr][nc] == '#') {
                        pending.push({nr, nc});
                    }
                }
            }
        }
    }
    return false;
}

bool Board::revealDFS(int row, int col) {
    if (!inside(row, col) || displayBoard[row][col] != '#') {
        return false;
    }

    if (hiddenBoard[row][col] == -1) {
        displayBoard[row][col] = '*';
        return true;
    }

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::stack<std::pair<int, int>> pending;
    pending.push({row, col});

    // DFS: process cells in last-in, first-out order.
    while (!pending.empty()) {
        auto current = pending.top();
        pending.pop();

        int r = current.first;
        int c = current.second;

        if (!inside(r, c) || visited[r][c] || displayBoard[r][c] != '#') {
            continue;
        }

        visited[r][c] = true;
        int value = hiddenBoard[r][c];
        displayBoard[r][c] = (value == 0) ? '.' : static_cast<char>('0' + value);

        if (value == 0) {
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) {
                        continue;
                    }
                    int nr = r + dr;
                    int nc = c + dc;
                    if (inside(nr, nc) && !visited[nr][nc] &&
                        displayBoard[nr][nc] == '#') {
                        pending.push({nr, nc});
                    }
                }
            }
        }
    }
    return false;
}

bool Board::toggleFlag(int row, int col) {
    if (!inside(row, col)) {
        return false;
    }
    if (displayBoard[row][col] == '#') {
        displayBoard[row][col] = 'F';
        return true;
    }
    if (displayBoard[row][col] == 'F') {
        displayBoard[row][col] = '#';
        return true;
    }
    return false;
}

bool Board::isMine(int row, int col) const {
    return inside(row, col) && hiddenBoard[row][col] == -1;
}

bool Board::isWon() const {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (hiddenBoard[row][col] != -1 && displayBoard[row][col] == '#') {
                return false;
            }
        }
    }
    return true;
}

bool Board::isCovered(int row, int col) const {
    return inside(row, col) && displayBoard[row][col] == '#';
}

bool Board::isFlagged(int row, int col) const {
    return inside(row, col) && displayBoard[row][col] == 'F';
}

bool Board::hasSafeCell() const {
    return rows * cols > mineCount;
}

int Board::getRows() const { return rows; }
int Board::getCols() const { return cols; }
int Board::getMineCount() const { return mineCount; }

int Board::getHiddenValue(int row, int col) const {
    return inside(row, col) ? hiddenBoard[row][col] : -2;
}

std::pair<int, int> Board::findFirstZero() const {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (hiddenBoard[row][col] == 0) {
                return {row, col};
            }
        }
    }
    return {-1, -1};
}

std::pair<int, int> Board::findFirstSafeCell() const {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (hiddenBoard[row][col] != -1) {
                return {row, col};
            }
        }
    }
    return {-1, -1};
}