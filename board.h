#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <utility>

using namespace std;

class Board {
private:
    int rows, cols, totalMines, flagCount;
    vector<vector<int>> hiddenGrid;    // -1 = mine, 0..8 = neighbor mines
    vector<vector<char>> displayGrid;  // # covered, F flag, . zero, 1..8

    void countAdjacentMines();
    bool isValid(int r, int c) const;

public:
    Board(int r = 9, int c = 9, int mines = 10);
    void setupBoard();
    void display(bool revealAll = false) const;

    bool revealBFS(int r, int c);
    bool revealDFS(int r, int c);
    bool toggleFlag(int r, int c);

    bool checkWin() const;
    bool isCovered(int r, int c) const { return isValid(r, c) && displayGrid[r][c] == '#'; }
    bool isFlagged(int r, int c) const { return isValid(r, c) && displayGrid[r][c] == 'F'; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    int getMinesLeft() const { return totalMines - flagCount; }
    pair<int, int> findHintCell() const;
};

#endif