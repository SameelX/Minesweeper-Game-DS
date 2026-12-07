// Includes the Board class declaration from board.h.
#include "board.h"

// Provides input and output functions such as cout.
#include <iostream>

// Provides random number functions such as rand() and srand().
#include <cstdlib>

// Provides time() to initialize random number generation.
#include <ctime>

// Provides the queue data structure for BFS.
#include <queue>

// Provides the stack data structure for DFS.
#include <stack>


// ANSI color codes are used to display colored text in the terminal.

// Resets the text color to normal.
#define RESET   "\033[0m"

// Makes the text bold.
#define BOLD    "\033[1m"

// Displays gray color.
#define GRAY    "\033[90m"

// Displays blue color.
#define BLUE    "\033[94m"

// Displays green color.
#define GREEN   "\033[92m"

// Displays red color.
#define RED     "\033[91m"

// Displays yellow color.
#define YELLOW  "\033[93m"

// Displays magenta color.
#define MAGENTA "\033[95m"

// Displays cyan color.
#define CYAN    "\033[96m"


// CONSTRUCTOR

// Constructor initializes the board with rows, columns, and mines.
Board::Board(int r, int c, int mines) {

    // Saves the given values in the class variables.
    rows = r;
    cols = c;
    totalMines = mines;

    // Initializes the random number generator using the current time.
    srand(time(0));

    // Calls the function to create the game board.
    setupBoard();
}


// CHECK VALID POSITION

// Checks whether the given row and column are inside the board.
bool Board::isValid(int r, int c) const {

    // Row must be between 0 and rows-1.
    // Column must be between 0 and cols-1.
    return (r >= 0 && r < rows && c >= 0 && c < cols);
}


// SETUP BOARD

// Creates the hidden board and display board and places mines.
void Board::setupBoard() {

    // Initially, no flags have been placed.
    flagCount = 0;

    // Creates a 2D integer vector filled with zero.
    // This grid stores mines and nearby mine counts.
    hiddenGrid.assign(rows, vector<int>(cols, 0));

    // Creates a 2D character vector filled with #.
    // # means all cells are hidden from the player.
    displayGrid.assign(rows, vector<char>(cols, '#'));

    // Keeps track of how many mines have been placed.
    int placed = 0;

    // Continues until all required mines are placed.
    while (placed < totalMines) {

        // Generates a random row and column.
        // Modulus (%) keeps the positions inside the board.
        int r = rand() % rows;
        int c = rand() % cols;

        // Checks whether this cell does not already contain a mine.
        if (hiddenGrid[r][c] != -1) {

            // Stores -1 to represent a mine.
            hiddenGrid[r][c] = -1;

            // Increases the number of placed mines.
            placed++;
        }
    }

    // Calculates how many mines are around every safe cell.
    countAdjacentMines();
}


// COUNT ADJACENT MINES

// Counts the mines surrounding each cell.
void Board::countAdjacentMines() {

    // Outer loop moves through every row.
    for (int r = 0; r < rows; r++) {

        // Inner loop moves through every column.
        for (int c = 0; c < cols; c++) {

            // If the current cell is already a mine, skip it.
            if (hiddenGrid[r][c] == -1)
                continue;

            // Stores the number of nearby mines.
            int mines = 0;

            // Checks the neighboring rows: above, same, and below.
            for (int dr = -1; dr <= 1; dr++)

                // Checks the neighboring columns: left, same, and right.
                for (int dc = -1; dc <= 1; dc++)

                    // Excludes the current cell itself.
                    // Checks that the neighbor is inside the board.
                    // Checks whether the neighboring cell contains a mine.
                    if ((dr != 0 || dc != 0) &&
                        isValid(r + dr, c + dc) &&
                        hiddenGrid[r + dr][c + dc] == -1)

                        // Increases the nearby mine counter.
                        mines++;

            // Saves the total nearby mines in the current cell.
            hiddenGrid[r][c] = mines;
        }
    }
}


// DISPLAY BOARD

// Displays the board on the screen.
// revealAll controls whether hidden cells should also be shown.
void Board::display(bool revealAll) const {

    // Displays the remaining number of mines in cyan color.
    cout << "\n  " << BOLD << CYAN
         << "Mines Left: " << getMinesLeft() << RESET << "\n";

    // Prints the column headings.
    cout << "      " << BOLD;

    // Displays column numbers starting from 1.
    for (int c = 0; c < cols; c++)
        cout << c + 1 << " ";

    // Resets the color and prints the board's top border.
    cout << RESET << "\n    +-------------------+\n";

    // Moves through every row.
    for (int r = 0; r < rows; r++) {

        // Prints the row number.
        cout << "  " << BOLD << r + 1 << RESET << " | ";

        // Moves through every column.
        for (int c = 0; c < cols; c++) {

            // Gets the character currently shown in this cell.
            char cell = displayGrid[r][c];

            // If revealAll is true and this cell is a mine,
            // display a * symbol.
            if (revealAll && hiddenGrid[r][c] == -1)
                cell = '*';

            // If revealAll is true and this cell is hidden,
            // show its actual nearby mine count.
            else if (revealAll && cell == '#')
                cell = (hiddenGrid[r][c] == 0)
                       ? '.'
                       : ('0' + hiddenGrid[r][c]);

            // Displays a covered cell in gray.
            if (cell == '#')
                cout << GRAY << "# " << RESET;

            // Displays an empty cell in gray.
            else if (cell == '.')
                cout << GRAY << ". " << RESET;

            // Displays a flag in yellow.
            else if (cell == 'F')
                cout << BOLD << YELLOW << "F " << RESET;

            // Displays a mine in red.
            else if (cell == '*')
                cout << BOLD << RED << "* " << RESET;

            // Displays number 1 in blue.
            else if (cell == '1')
                cout << BOLD << BLUE << "1 " << RESET;

            // Displays number 2 in green.
            else if (cell == '2')
                cout << BOLD << GREEN << "2 " << RESET;

            // Displays number 3 in red.
            else if (cell == '3')
                cout << BOLD << RED << "3 " << RESET;

            // Displays all other numbers in magenta.
            else
                cout << BOLD << MAGENTA << cell << " " << RESET;
        }

        // Prints the right border after each row.
        cout << "|\n";
    }

    // Prints the bottom border of the board.
    cout << "    +-------------------+\n\n";
}


// REVEAL USING BFS

// Reveals a cell and its connected empty area using Breadth-First Search.
bool Board::revealBFS(int r, int c) {

    // If the position is invalid or the cell is not covered,
    // no action is performed.
    if (!isValid(r, c) || displayGrid[r][c] != '#')
        return false;

    // Checks whether the selected cell contains a mine.
    if (hiddenGrid[r][c] == -1) {

        // Shows the mine using *.
        displayGrid[r][c] = '*';

        // Returns true to indicate that a mine was hit.
        return true;
    }

    // Creates a visited grid to avoid processing a cell twice.
    // Initially, every position is false.
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    // Creates a queue to store row and column positions.
    // BFS uses FIFO: First In, First Out.
    queue<pair<int, int>> q;

    // Adds the selected cell to the queue.
    q.push(make_pair(r, c));

    // Marks the starting cell as visited.
    visited[r][c] = true;

    // Continues while the queue contains cells.
    while (!q.empty()) {

        // Gets the first position from the queue.
        pair<int, int> curr = q.front();

        // Removes that position from the queue.
        q.pop();

        // Stores the current row and column.
        int cr = curr.first;
        int cc = curr.second;

        // Gets the actual value of the current cell.
        int val = hiddenGrid[cr][cc];

        // If the value is zero, display a dot.
        // Otherwise, convert the number into a character.
        displayGrid[cr][cc] = (val == 0) ? '.' : ('0' + val);

        // If the current cell has zero nearby mines,
        // check all its neighboring cells.
        if (val == 0) {

            // Checks neighboring rows.
            for (int dr = -1; dr <= 1; dr++)

                // Checks neighboring columns.
                for (int dc = -1; dc <= 1; dc++) {

                    // Calculates the neighboring position.
                    int nr = cr + dr;
                    int nc = cc + dc;

                    // Checks that the neighbor is valid,
                    // not visited, and still covered.
                    if (isValid(nr, nc) &&
                        !visited[nr][nc] &&
                        displayGrid[nr][nc] == '#') {

                        // Marks the neighbor as visited.
                        visited[nr][nc] = true;

                        // Adds the neighbor to the queue.
                        q.push(make_pair(nr, nc));
                    }
                }
        }
    }

    // Returns false because no mine was hit.
    return false;
}


// REVEAL USING DFS

// Reveals a cell and its connected empty area using Depth-First Search.
bool Board::revealDFS(int r, int c) {

    // Checks whether the selected position is valid and covered.
    if (!isValid(r, c) || displayGrid[r][c] != '#')
        return false;

    // Checks whether the selected cell contains a mine.
    if (hiddenGrid[r][c] == -1) {

        // Displays the mine.
        displayGrid[r][c] = '*';

        // Returns true because a mine was hit.
        return true;
    }

    // Creates a visited grid to prevent repeated processing.
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    // Creates a stack to store row and column positions.
    // DFS uses LIFO: Last In, First Out.
    stack<pair<int, int>> s;

    // Pushes the selected cell onto the stack.
    s.push(make_pair(r, c));

    // Marks the starting cell as visited.
    visited[r][c] = true;

    // Continues while the stack is not empty.
    while (!s.empty()) {

        // Gets the top position from the stack.
        pair<int, int> curr = s.top();

        // Removes the top position from the stack.
        s.pop();

        // Stores the current row and column.
        int cr = curr.first;
        int cc = curr.second;

        // Gets the actual value of the current cell.
        int val = hiddenGrid[cr][cc];

        // Displays a dot for zero or a number for other cells.
        displayGrid[cr][cc] = (val == 0) ? '.' : ('0' + val);

        // If the current cell has zero nearby mines,
        // check its neighboring cells.
        if (val == 0) {

            // Checks neighboring rows.
            for (int dr = -1; dr <= 1; dr++)

                // Checks neighboring columns.
                for (int dc = -1; dc <= 1; dc++) {

                    // Calculates the neighboring row and column.
                    int nr = cr + dr;
                    int nc = cc + dc;

                    // Checks that the neighbor is valid,
                    // not visited, and still covered.
                    if (isValid(nr, nc) &&
                        !visited[nr][nc] &&
                        displayGrid[nr][nc] == '#') {

                        // Marks the neighbor as visited.
                        visited[nr][nc] = true;

                        // Adds the neighbor to the stack.
                        s.push(make_pair(nr, nc));
                    }
                }
        }
    }

    // Returns false because no mine was hit.
    return false;
}


// TOGGLE FLAG

// Places a flag or removes an existing flag.
bool Board::toggleFlag(int r, int c) {

    // Checks whether the selected position is valid.
    if (!isValid(r, c))
        return false;

    // If the cell is covered, place a flag.
    if (displayGrid[r][c] == '#') {

        // Changes the cell from # to F.
        displayGrid[r][c] = 'F';

        // Increases the flag counter.
        flagCount++;

        // Returns true because the flag was placed.
        return true;
    }

    // If the cell already contains a flag, remove it.
    if (displayGrid[r][c] == 'F') {

        // Changes the cell from F back to #.
        displayGrid[r][c] = '#';

        // Decreases the flag counter.
        flagCount--;

        // Returns true because the flag was removed.
        return true;
    }

    // If the cell is already revealed, no change is made.
    return false;
}


// CHECK WIN

// Checks whether the player has revealed every safe cell.
bool Board::checkWin() const {

    // Goes through every row.
    for (int r = 0; r < rows; r++)

        // Goes through every column.
        for (int c = 0; c < cols; c++)

            // If a safe cell is still covered, the player has not won.
            if (hiddenGrid[r][c] != -1 && displayGrid[r][c] == '#')
                return false;

    // If no safe covered cell exists, the player has won.
    return true;
}


// FIND HINT CELL

// Finds a safe covered cell that can be suggested to the player.
pair<int, int> Board::findHintCell() const {

    // Initially, no safe cell has been found.
    // -1, -1 means no valid position.
    pair<int, int> safe = make_pair(-1, -1);

    // Checks every row.
    for (int r = 0; r < rows; r++)

        // Checks every column.
        for (int c = 0; c < cols; c++)

            // Finds a cell that is covered and does not contain a mine.
            if (displayGrid[r][c] == '#' && hiddenGrid[r][c] != -1) {

                // If the cell has zero nearby mines,
                // return it immediately as the preferred hint.
                if (hiddenGrid[r][c] == 0)
                    return make_pair(r, c);

                // If no safe cell has been saved yet,
                // save the current safe cell.
                if (safe.first == -1)
                    safe = make_pair(r, c);
            }

    // Returns the saved safe cell.
    // If no safe cell exists, returns (-1, -1).
    return safe;
}