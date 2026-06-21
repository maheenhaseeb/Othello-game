#include "trackHistory.h"
#include <iostream>
using namespace std;

trackHistory::trackHistory() : first(NULL), curr(NULL), last(NULL), currMove(0), totalMoves(0), winner('n') {}

trackHistory::~trackHistory() {
    first = NULL;
    curr = NULL;
    last = NULL;
    currMove = 0;
    totalMoves = 0;
    winner = 'n';
}

void trackHistory::insert(grid newG) {
    Move *move = new Move;
    move->previous = NULL;
    move->next = NULL;

    //copy board 
    for(int i = 0; i < 8; i++) 
        for(int j = 8; j < 8; j++)
             move->grid[i][j] = newG[i][j];

     //position new move into LL
     if(totalMoves == 0) {
        first = curr = last = move;
     } else {
        last->next = move;
        move->previous = last;
        last = move;
     }    

     totalMoves++;
     ChangeFilter();
}

int trackHistory::getcurrMove() {
    return currMove;
}

int trackHistory::gettotalMoves() {
    return totalMoves;
}

void trackHistory::setwinner(char res) {
    winner = res;
}

bool trackHistory::Next() {
    if(currMove >= totalMoves - 1)
        return false;
    curr = curr->next;
    currMove++;
    return true;    
}

bool trackHistory::Previous() {
    if(currMove == 0)
        return false;
    curr = curr->previous;
    currMove--;
    return true;    
}

void trackHistory::ChangeFilter() {
    if(last->previous == NULL)
         return;
    Move *prev = last->previous;

    for(int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int prevVal = prev->grid[i][j];
            int currVal = last->grid[i][j];

            if(currVal == -1)   //skip empty tiles 
                continue;
            if(prevVal == currVal)   //nothing happened -> skip 
                continue;    
            //change filter logic -> convert normal values to special values   
            if(prevVal == -1) {
                last->grid[i][j] = (currVal == 0) ? 4 : 5;
            }
            else if (prevVal == 2) {
                last->grid[i][j] = (currVal == 0) ? 0 : 3;
            }
            else if (prevVal == 3) {
                last->grid[i][j] = (currVal == 1) ? 1 : 2;
            }
            else if (prevVal == 4) {
                last->grid[i][j] = (currVal == 0) ? 0 : 3;
            }
            else if (prevVal == 5) {
                last->grid[i][j] = (currVal == 1) ? 1 : 2;
            }
            else if (currVal == 0) {
                last->grid[i][j] = 2; //new white
            }
            else {
                last->grid[i][j] = 3; //new black
            }
        }
    }
}

void trackHistory::print() {
    cout << "\n   1   2   3   4   5   6   7   8\n";
    for (int i = 0; i < 8; i++)
    {
        cout << i + 1 << " ";
        for (int j = 0; j < 8; j++)
        {
            int val = curr->grid[i][j];

            //board display
            if (val == 0)
                cout << "\033[43;37m O \033[0m";      // white
            else if (val == 1)
                cout << "\033[43;30m O \033[0m";      // black
            else if (val == 2)
                cout << "\033[42;37m O \033[0m";      // new white
            else if (val == 3)
                cout << "\033[42;30m O \033[0m";      // new black
            else if (val == 4)
                cout << "\033[44;37m O \033[0m";      // placed white
            else if (val == 5)
                cout << "\033[44;30m O \033[0m";      // placed black
            else
                cout << "\033[43;31m   \033[0m";      // empty
            if (j != 7)
                cout << "\033[43;30m|\033[0m";
        }

        //middle separator row
        if (i == 3) {
            cout << "\033[30;30m . \033[0m"<< "\n  \033[43;30m-------------------------------\033[0m Y\n";
        }
        else if (i != 7) {
            cout << "\033[30;30m . \033[0m"<< "\n  \033[43;30m-------------------------------\033[0m"<< "\033[30;30m . \033[0m\n";
        }
    }
    cout << "\033[30;30m . \033[0m"<< "\n   . . . . . . . X . . . . . . . .\n\n";
}
