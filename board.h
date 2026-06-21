#include <iostream>
#include <string>
#include <vector>
#include "node.h"
#pragma once

struct Position
{
    int x;
    int y;
    Position(int a,int b)
    {
        x = a;
        y = b;
    }
};

class Board
{
    private:
    Node* board[8][8];
    int pieces;
    
    bool Iterate(int& y,int& x,const int mode,const int direction);
    public:
    Board();

    ~Board();
    bool Valid(int row,int col,int currentplayer); 
    int getpieces();
    int getpiececolor(int x,int y);
    void Update(int grid[8][8]);
    bool placepiece(int row,int col,int currentplayer);
    int getscore(int color);
    void display();
    char winner();
    void SetBoard(int grid[8][8]);
    int Foresight(int row,int col,int color);
    bool OnFrontier(int y, int x);
    void Print();
    vector<Position>UpdateMoveSet(int colo,bool print=false);
    bool ValidCoordinates(vector<Position>v,Position);



};
