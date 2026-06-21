#include <iostream>
#include "board.h"
using namespace std;

Board::Board()
{
    pieces = 0;

    // Create all nodes
    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            board[i][j] = new Node();
}

Board::~Board()
{
    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            delete board[i][j];
}

bool Board::Valid(int row, int col, int color)
{
    //out of bounds
    if(row < 0 || row > 7 || col < 0 || col > 7)
        return false;

    //occupied
    if(board[row][col]->getpiececolor() != -1)
        return false;

    return true;
}

bool Board::placepiece(int row, int col, int color)
{
    if(!Valid(row, col, color))
        return false;

    board[row][col]->SetColor(color);
    board[row][col]->FlipRequest(color);
    pieces++;

    return true;
}

int Board::getpieces()
{
    return pieces;
}

int Board::getpiececolor(int x, int y)
{
    return board[x][y]->getpiececolor();
}

void Board::Update(int grid[8][8])
{
    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            board[i][j]->SetColor(grid[i][j]);
}

int Board::getscore(int color)
{
    int score = 0;

    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            if(board[i][j]->getpiececolor() == color)
                score++;

    return score;
}

void Board::display()
{
    for(int i = 0; i < 8; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            cout << board[i][j]->getpiececolor() << " ";
        }
        cout << endl;
    }
}

char Board::winner()
{
    int black = getscore(0);
    int white = getscore(1);

    if(black > white) return 'B';
    if(white > black) return 'W';
    return 'T';
}

void Board::Print()
{
    int current;
    for(int i = 0;i<8;i++)
    {
        for(int j = 0;j<8;j++)
        {
           int c = board[i][j]->getpiececolor();
           if(c == -1)
           {
                cout << "." << endl;
           }
           else if(c == 0)
           {
            cout << "0" << endl;
           }
           else
           {
                cout << "x" << endl;

           }
        }
    }
}