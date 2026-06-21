#include "node.h"
Node::Node() {
	Color = -1;
	north = NULL;
	northEast = NULL;
	east = NULL;
	southEast = NULL;
	south = NULL;
	southWest = NULL;
	west = NULL;
	northWest = NULL;
}

Node::~Node() {
	Color = -1;
	north = NULL;
	northEast = NULL;
	east = NULL;
	southEast = NULL;
	south = NULL;
	southWest = NULL;
	west = NULL;
	northWest = NULL;
}

void Node::linkNodes(Node* n, Node* ne, Node* e, Node* se, Node* s, Node* sw, Node* w, Node* nw) {
	north = n;
	northEast = ne;
	east = e;
	southEast = se;
	south = s;
	southWest = sw;
	west = w;
	northWest = nw;
}

void Node::SetColor(int color) {
	Color = color;
}

int Node::getpiececolor() {
	return Color;
}

void Node::Flip() {
	Color = (Color == 0) ? 1 : 0;
}

bool Node::FlipRequest(int color) {
	int n = 0;
	if (north != NULL)
		n += north->FlipRequest(color, "north");
	if (northEast != NULL)
		n += northEast->FlipRequest(color, "northEast");
	if (east != NULL)
		n += east->FlipRequest(color, "east");
	if (southEast != NULL)
		n += southEast->FlipRequest(color, "southEast");
	if (south != NULL)
		n += south->FlipRequest(color, "south");
	if (southWest != NULL)
		n += southWest->FlipRequest(color, "southWest");
	if (west != NULL)
		n += west->FlipRequest(color, "west");
	if (northWest != NULL)
		n += northWest->FlipRequest(color, "northWest");
	if (n > 0)
		return true;
	return false;
}

bool Node::FlipRequest(int color, string direction) {         //flips pieces and returns a boolean that determines if something has been flipped
	if (Color == -1) {          //if edge is reached, stop flip request
		return false;
	}
	else if (Color != color) {        //If curr color does not match the color of placed piece, continue sending requests in same direction
		bool status;
		if (direction == "north") {
			if (north == NULL)
				return false;
			status = north->FlipRequest(color, direction);
		}
		else if (direction == "northEast") {
			if (northEast == NULL)
				return false;
			status = northEast->FlipRequest(color, direction);
		}
		else if (direction == "east") {
			if (east == NULL)
				return false;
			status = east->FlipRequest(color, direction);
		}
		else if (direction == "southEast") {
			if (southEast == NULL)
				return false;
			status = southEast->FlipRequest(color, direction);
		}
		else if (direction == "south") {
			if (south == NULL)
				return false;
			status = south->FlipRequest(color, direction);
		}
		else if (direction == "southWest") {
			if (southWest == NULL)
				return false;
			status = southWest->FlipRequest(color, direction);
		}
		else if (direction == "west") {
			if (west == NULL)
				return false;
			status = west->FlipRequest(color, direction);
		}
		else {
			if (northWest == NULL)
				return false;
			status = northWest->FlipRequest(color, direction);
		}
		if (status)
			Flip();
		return status;
	}
	else {
		//if same color is reached, flip everything in between
		return true;
	}
}

