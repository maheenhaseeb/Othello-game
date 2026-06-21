#include "ai.h"

const int blackDisc = 1;
const int whiteDisc = 0;
const int emptyCell = -1;

void ai::init(int aiPlayer) {
    _aiPlayer = aiPlayer;
    _humanPlayer = (_aiPlayer == blackDisc ? whiteDisc : blackDisc);
}

aiNavigate ai::BestMove(Board board, bool displayAI) {

    int depth, eval, moveNum;
    int depthLimit = 3;
    movesMade = 0;

    aiNavigate move, Bmove;   //bestMove=Bmove

    aiNavigate moves[60];
    int movesCount = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if ((board.getpiececolor(x, y) == emptyCell) && 
                (board.Foresight(y, x, _aiPlayer)) > 0) 
            {
                moves[movesCount].x = x;
                moves[movesCount].y = y;
                movesCount++;
            }
        }
    }

    for (depth = 0; depth < depthLimit; depth++) {
        int alpha = INT_MIN, beta = INT_MAX;
        int randMove = 1;

        for (int i = 0; i < movesCount; i++) {

            int currentGrid[8][8];
            board.Update(currentGrid);

            Board child;
            child.SetBoard(currentGrid);

            child.placepiece(moves[i].y, moves[i].x, _aiPlayer);
            movesMade++;

            eval = performMiniMax(child, depth, alpha, beta, _aiPlayer, displayAI);

            if (eval > alpha) {
                move = moves[i];
                moveNum = i;
                alpha = eval;
            }
            else if (eval == alpha) {
                if (((rand() % randMove++) - 1) == 0) {
                    move = moves[i];
                    moveNum = i;
                }
            }
        }
    }

    Bmove = move;
    return Bmove;
}

int ai::heuristic(Board b) {

    double piececount, corners, potentialCorners, edges, frontier, mobility;
    int mine, opp;

    int pW = 2 * (b.getscore(_aiPlayer) + b.getscore(_humanPlayer));
    int cW = 5000;
    int pcW = 2000;
    int fW = 200;
    int eW = 50;
    int mW = 10 * (100 - (b.getscore(_aiPlayer) + b.getscore(_humanPlayer)));

    piececount = (100.0 * b.getscore(_aiPlayer)) / 
        (b.getscore(_aiPlayer) + b.getscore(_humanPlayer));

    mine = opp = 0;

    auto checkCorner = [&](int x, int y) {
        int c = b.getpiececolor(x, y);
        if (c == _aiPlayer) mine++;
        else if (c == _humanPlayer) opp++;
    };

    checkCorner(0,0); checkCorner(0,7);
    checkCorner(7,0); checkCorner(7,7);

    corners = 25.0 * (mine - opp);

    int myEdges = 0, oppEdges = 0;
    int myFrontier = 0, oppFrontier = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            if (i == 0 || i == 7 || j == 0 || j == 7) {
                if (b.getpiececolor(i, j) == _aiPlayer) myEdges++;
                else if (b.getpiececolor(i, j) == _humanPlayer) oppEdges++;
            }
            else if (b.getpiececolor(i, j) != 0) {

                if (b.OnFrontier(i, j)) {
                    if (b.getpiececolor(i, j) == _aiPlayer) myFrontier++;
                    else if (b.getpiececolor(i, j) == _humanPlayer) oppFrontier++;
                }
            }
        }
    }

    edges = 100.0 * myEdges / (myEdges + oppEdges);
    frontier = -100 * (myFrontier - oppFrontier);

    aiNavigate aiNav[60], humanMoves[60];    //aiMoves=aiNav
    int aiCount = 0, humanCount = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (b.getpiececolor(x, y) == emptyCell) {

                if (b.Foresight(y, x, _aiPlayer) > 0) {
                    aiNav[aiCount].x = x;
                    aiNav[aiCount].y = y;
                    aiCount++;
                }

                if (b.Foresight(y, x, _humanPlayer) > 0) {
                    humanMoves[humanCount].x = x;
                    humanMoves[humanCount].y = y;
                    humanCount++;
                }
            }
        }
    }

    mobility = 100.0 * aiCount / (aiCount + humanCount);
    opp = 0;
    for (int i = 0; i < humanCount; i++) {
        if ((humanMoves[i].x == 0 && humanMoves[i].y == 0) ||
            (humanMoves[i].x == 7 && humanMoves[i].y == 0) ||
            (humanMoves[i].x == 0 && humanMoves[i].y == 7) ||
            (humanMoves[i].x == 7 && humanMoves[i].y == 7))
        {
            opp++;
        }
    }

    potentialCorners = -25.0 * opp;

    return pW * piececount + 
           cW * corners +
           pcW * potentialCorners +
           eW * edges +
           fW * frontier +
           mW * mobility;
}

int ai::performMiniMax(Board board, int depth, int alpha, int beta, int player, bool displayAI) {

    int a = alpha, b = beta;

    if (displayAI) board.Print();

    if (depth == 0)
        return heuristic(board);
    else
        depth--;

    aiNavigate moves[60];
    int movesCount = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (board.getpiececolor(x, y) == emptyCell &&
                board.Foresight(y, x, player) > 0)
            {
                moves[movesCount].x = x;
                moves[movesCount].y = y;
                movesCount++;
            }
        }
    }

    if (player == _aiPlayer) {

        int v = INT_MIN;

        for (int i = 0; i < movesCount; i++) {

            int currentGrid[8][8];
            board.Update(currentGrid);
            Board child;
            child.SetBoard(currentGrid);

            child.placepiece(moves[i].y, moves[i].x, player);
            movesMade++;

            int eval = performMiniMax(child, depth, a, b, _humanPlayer, displayAI);

            if (eval > v) v = eval;
            if (v >= beta) return v;

            if (v > a) a = v;
        }

        return v;
    }
    else {

        int v = INT_MAX;

        for (int i = 0; i < movesCount; i++) {

            int currentGrid[8][8];
            board.Update(currentGrid);
            Board child;
            child.SetBoard(currentGrid);

            child.placepiece(moves[i].y, moves[i].x, player);
            movesMade++;

            int eval = performMiniMax(child, depth, a, b, _aiPlayer, displayAI);

            if (eval < v) v = eval;
            if (v <= a) return v;

            if (v < b) b = v;
        }

        return v;
    }
}
