#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <utility>

class Board {
private:
    int rows;
    int cols;
    int mineCount;
    std::vector<std::vector<int>> hiddenBoard; // -1 = mine, 0..8 = adjacent mines
    std::vector<std::vector<char>> displayBoard; // # covered, F flagged, . zero, 1..8 revealed

    void calculateNumbers();
    bool inside(int row, int col) const;

public:
    Board(int rowCount = 9, int colCount = 9, int mines = 10);

    void reset();
    void print(bool revealAll = false) const;

    bool revealBFS(int row, int col);
    bool revealDFS(int row, int col);
    bool toggleFlag(int row, int col);

    bool isMine(int row, int col) const;
    bool isWon() const;
    bool isCovered(int row, int col) const;
    bool isFlagged(int row, int col) const;
    bool hasSafeCell() const;

    int getRows() const;
    int getCols() const;
    int getMineCount() const;
    int getHiddenValue(int row, int col) const;
    std::pair<int, int> findFirstZero() const;
    std::pair<int, int> findFirstSafeCell() const;
};

#endif