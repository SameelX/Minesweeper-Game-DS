#ifndef BOARD_H
#define BOARD_H

// Include vector to store the game board in rows and columns.
#include <vector>

// Include utility to use pair<int, int> for row and column coordinates.
#include <utility>

// Allows us to write vector and pair instead of std::vector and std::pair.
using namespace std;

// Board class contains all the data and functions of our Minesweeper game.
class Board {

private:

    // Stores the number of rows, columns, total mines, and placed flags.
    int rows, cols, totalMines, flagCount;

    // Hidden board stores the actual game information.
    // -1 means a mine, while 0 to 8 means nearby mine count.
    vector<vector<int>> hiddenGrid;

    // Display board stores what the player can currently see.
    // # means covered, F means flag, . means zero, and 1 to 8 means mine count.
    vector<vector<char>> displayGrid;

    // Counts the number of mines around each cell.
    // Private means this function is used inside the Board class.
    void countAdjacentMines();

    // Checks whether a row and column position is inside the board.
    // const means this function does not change the board.
    bool isValid(int r, int c) const;


public:

    // Constructor creates the board.
    // Default board size is 9 rows, 9 columns, and 10 mines.
    Board(int r = 9, int c = 9, int mines = 10);

    // Creates the board and places mines randomly.
    void setupBoard();

    // Displays the game board.
    // revealAll is false by default, so hidden cells remain hidden.
    void display(bool revealAll = false) const;

    // Reveals empty cells using Breadth-First Search.
    // Returns true if a mine is hit.
    bool revealBFS(int r, int c);

    // Reveals empty cells using Depth-First Search.
    // Returns true if a mine is hit.
    bool revealDFS(int r, int c);

    // Places or removes a flag on a covered cell.
    bool toggleFlag(int r, int c);

    // Checks whether the player has won the game.
    bool checkWin() const;

    // Checks whether a cell is covered.
    // Returns true if the position is valid and contains #.
    bool isCovered(int r, int c) const {
        return isValid(r, c) && displayGrid[r][c] == '#';
    }

    // Checks whether a cell contains a flag.
    // Returns true if the position is valid and contains F.
    bool isFlagged(int r, int c) const {
        return isValid(r, c) && displayGrid[r][c] == 'F';
    }

    // Returns the total number of rows in the board.
    int getRows() const {
        return rows;
    }

    // Returns the total number of columns in the board.
    int getCols() const {
        return cols;
    }

    // Returns the remaining mines by subtracting placed flags.
    int getMinesLeft() const {
        return totalMines - flagCount;
    }

    // Finds a safe cell that can be suggested as a hint.
    // pair stores the row and column of that cell.
    pair<int, int> findHintCell() const;
};

// Ends the Board class declaration and header file.
#endif