#include <iostream>
#pragma once
using namespace std;

class Node {
private:
	int Color; //0 for white, 1 for black, -1 for empty
	Node* north;
	Node* northEast;
	Node* east;
	Node* southEast;
	Node* south;
	Node* southWest;
	Node* west;
	Node* northWest;

public:
	Node();
	~Node();
	void linkNodes(Node* n, Node* ne, Node* e, Node* se, Node* s, Node* sw, Node* w, Node* nw);
	void SetColor(int color);
	int getpiececolor();
	void Flip();
	bool FlipRequest(int color);
	bool FlipRequest(int color, string direction);
};

