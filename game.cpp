#include "board.h"
#include <iostream>
#include <limits>
using namespace std;

void runGame()
{
    Board game;

    const int TOTAL_SAFE_CELLS = 71;

    int row, col;
    char choice;

    bool gameOver = false;

    cout << "\n=================================\n";
    cout << "       MINESWEEPER GAME\n";
    cout << "=================================\n";
    cout << "Board Size: 9 x 9\n";
    cout << "Total Mines: 10\n\n";

    cout << "Instructions:\n";
    cout << "R row col = Reveal a cell\n";
    cout << "F row col = Place or remove a flag\n";
    cout << "Q         = Quit the game\n";
    cout << "\nExample: R 2 3\n";
    cout << "         F 4 5\n\n";

    while (!gameOver)
    {
        game.displayBoard();

        cout << "\nRevealed Safe Cells: "
             << game.getRevealedSafeCount()
             << " / " << TOTAL_SAFE_CELLS << endl;

        cout << "Flags Placed: "
             << game.getFlagCount() << " / 10" << endl;

        cout << "\nEnter your move (R/F/Q): ";

        cin >> choice;

        // Convert input to uppercase
        if (choice >= 'a' && choice <= 'z')
        {
            choice = choice - 32;
        }

        // Quit the game
        if (choice == 'Q')
        {
            cout << "\nYou quit the game!\n";
            game.displayBoard(true);
            break;
        }

        // Check whether the command is valid
        if (choice != 'R' && choice != 'F')
        {
            cout << "\nInvalid command! Please enter R, F or Q.\n";
            continue;
        }

        cout << "Enter row (0-8): ";
        cin >> row;

        cout << "Enter column (0-8): ";
        cin >> col;

        // Handle invalid input
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input! Please enter numbers.\n";
            continue;
        }

        // Check board boundaries
        if (row < 0 || row >= 9 || col < 0 || col >= 9)
        {
            cout << "\nInvalid position! Choose between 0 and 8.\n";
            continue;
        }

        // Reveal a cell
        if (choice == 'R')
        {
            if (game.isFlagged(row, col))
            {
                cout << "\nThis cell is flagged. Remove the flag first.\n";
                continue;
            }

            if (!game.revealCell(row, col))
            {
                cout << "\nBOOM! You hit a mine!\n";
                cout << "GAME OVER!\n";

                game.displayBoard(true);
                gameOver = true;
                continue;
            }

            cout << "\nCell revealed successfully!\n";
        }

        // Place or remove a flag
        else if (choice == 'F')
        {
            if (game.toggleFlag(row, col))
            {
                cout << "\nFlag status changed successfully!\n";
            }
            else
            {
                cout << "\nCannot place a flag on a revealed cell!\n";
            }
        }

        // Check winning condition
        if (game.getRevealedSafeCount() == TOTAL_SAFE_CELLS)
        {
            cout << "\n=================================\n";
            cout << "       CONGRATULATIONS!\n";
            cout << "       YOU WIN THE GAME!\n";
            cout << "=================================\n";

            game.displayBoard(true);
            gameOver = true;
        }
    }

    cout << "\nThank you for playing Minesweeper!\n";
}
