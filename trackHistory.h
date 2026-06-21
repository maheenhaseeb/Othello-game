#pragma once 
#include<iostream>
using namespace std;

typedef int grid[8][8];

struct Move {
    Move *previous;
    Move *next;
    grid grid;
};

class trackHistory {
    private: 
         Move *first;
         Move *curr;
         Move *last;
         int currMove;
         int totalMoves;
         char winner;
         void ChangeFilter();

    public:
          trackHistory();
          ~trackHistory();
          void insert(grid newG);  //add a move
          int getcurrMove();
          int gettotalMoves();
          void setwinner(char res);   //winner controls
          char getwinner();
          bool Next();
          bool Previous();
          void print();
};