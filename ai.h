#pragma once
#include "board.h"

struct aiNavigate {
	aiNavigate() {};
	aiNavigate(int Score) : score(Score) {};
	int x{};
	int y{};
	int score{};
};

class ai {
public:
	void init(int aiPlayer);
	aiNavigate BestMove(Board board, bool displayAI);
	int movesMade;
	int accumulatedMoves{ 0 };

private:
	int performMiniMax(Board board, int depth, int alpha, int beta, int player, bool displayAI);
	int heuristic(Board b);
	int _aiPlayer;
	int _humanPlayer;
};