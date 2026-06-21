#pragma once
#include <iostream>
#include "trackHistory.h"
using namespace std;

typedef trackHistory ItemType;

class history
{
    private:
    struct Record
    {
        ItemType item;
        Record* next;
    };

    int totalmoves;
    Record* top;

    public:
    history();
    ~history();

    bool empty(); //checks if space
    void insert(ItemType &item); //inserts new record
    void deleterec(int index); //deletes records
    void display(); //displays
    ItemType get(int index); //traverses

};