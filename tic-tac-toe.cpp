#include <iostream>

using namespace std;

char board[3][3];

char currentPlayer;

void initializeBoard()
{
    char position = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = position++;
        }
    }
}

void displayBoard()
{
    cout << "\n";

    for(int i = 0; i < 3; i++)
    {
        cout << " ";

        for(int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if(j < 2)
            {
                cout << " | ";
            }
        }

        if(i < 2)
        {
            cout << "\n-----------\n";
        }
    }

    cout << "\n";
}

bool makeMove(int choice)
{
    char symbol = currentPlayer;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] == choice + '0')
            {
                board[i][j] = symbol;
                return true;
            }
        }
    }

    return false;
}

bool checkWin()
{
    // Check rows
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
        {
            return true;
        }
    }

    // Check columns
    for(int j = 0; j < 3; j++)
    {
        if(board[0][j] == board[1][j] &&
           board[1][j] == board[2][j])
        {
            return true;
        }
    }

    // Check diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
    {
        return true;
    }

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
    {
        return true;
    }

    return false;
}

bool checkDraw()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != 'X' &&
               board[i][j] != 'O')
            {
                return false;
            }
        }
    }

    return true;
}

void switchPlayer()
{
    if(currentPlayer == 'X')
    {
        currentPlayer = 'O';
    }
    else
    {
        currentPlayer = 'X';
    }
}

int main()
{
    char replay;

    do
    {
        initializeBoard();

        currentPlayer = 'X';

        bool gameOver = false;

        while(!gameOver)
        {
            int choice;

            displayBoard();

            cout << "\nPlayer "
                 << currentPlayer
                 << ", enter position (1-9): ";

            cin >> choice;

            if(choice < 1 || choice > 9)
            {
                cout << "\nInvalid Position!\n";
                continue;
            }

            if(!makeMove(choice))
            {
                cout << "\nPosition Already Taken!\n";
                continue;
            }

            if(checkWin())
            {
                displayBoard();

                cout << "\nPlayer "
                     << currentPlayer
                     << " Wins!\n";

                gameOver = true;
            }
            else if(checkDraw())
            {
                displayBoard();

                cout << "\nGame Draw!\n";

                gameOver = true;
            }
            else
            {
                switchPlayer();
            }
        }

        cout << "\nDo you want to play again? (y/n): ";
        cin >> replay;

    } while(replay == 'y' || replay == 'Y');

    cout << "\nThanks for playing!\n";

    return 0;
}