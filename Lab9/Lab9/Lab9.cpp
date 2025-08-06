#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include <iostream>
#include "TestSuite.h"
#include "Point.h"
#include "Gameboard.h"
#include "ConcreteChessPieces.h"
#include "GameboardItem.h"
#include "Chessboard.h"
#include "ChessGame.h"


int main()
{
    //_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    TestSuite::runTestSuite();

    //Gameboard board;
    //board.setContent(Point(3, 1), new Blocker(board));
    //board.setContent(Point(4, 0), new King(board));
    //board.setContent(Point(1, 0), new Knight(board));
    //board.printToConsole();

    //Chessboard board;
    //board.setContent(ColRowPair{ 'd', '7' }, new Blocker(board));
    //board.setContent(ColRowPair{ 'e', '8' }, new King(board));
    //board.setContent(ColRowPair{ 'b', '8' }, new Knight(board));
    //board.printToConsole();

    ChessGame game;
    game.runGameLoop();

    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
}

