#include "Chessboard.h"
#include "ConcreteChessPieces.h"
#include "Blocker.h"
#include "ChessGame.h"
#include <iostream>
#include <string>
#include <fstream>

ChessGame::ChessGame()
{    
    board.setContent(ColRowPair{ 'd', '7' }, new Blocker(board));
    board.setContent(ColRowPair{ 'e', '8' }, new King(board));
    board.setContent(ColRowPair{ 'b', '8' }, new Knight(board));
}


ChessGame::~ChessGame() {
    pActiveChessPiece = nullptr;
}

void ChessGame::showMenu() {
    std::cout << "  [a??] set active piece (eg: ac5)\n";
    std::cout << "  [m??] move active piece (eg: mc5)\n";
    std::cout << "  [s] save board to file\n"; 
    std::cout << "  [q] quit\n";
}


Command ChessGame::convertInputToCommand(const std::string& input) {
    Command command;
    if (input.length() >= 1) {
        switch (input[0]) {
        case 'a':
            if (input.length() >= 3) {
                command.action = Action::setActivePiece;
                command.loc.col = input[1];
                command.loc.row = input[2];
                command.isValid = board.isColRowValid(command.loc);
            }
            break;
        case'm':
            if (input.length() >= 3) {
                command.action = Action::moveActivePiece;
                command.loc.col = input[1];
                command.loc.row = input[2];
                command.isValid = board.isColRowValid(command.loc);
            }
            break;
        case 's':           
            command.action = Action::save;
            command.isValid = true;           
            break;

        case 'q':
            command.action = Action::quit;
            command.isValid = true;
            break;
        }        
    } 
    return command;
}


Command ChessGame::promptForCommand() {
    std::string input{};
    std::cout << "Command?: ";
    std::getline(std::cin, input);
    return convertInputToCommand(input);
}


void ChessGame::handleCommand(const Command& command) {

    if (command.isValid) {
        switch (command.action) {

        case Action::setActivePiece:
            std::cout << "Setting active piece to: [col:" << command.loc.col << ", row:" << command.loc.row << "].\n";
            setActiveChessPiece(command.loc);
            break;

        case Action::moveActivePiece:            
            std::cout << "Moving active piece to: [col:" << command.loc.col << ", row:" << command.loc.row << "].\n";
            moveActiveChessPiece(command.loc);            
            break;

        case Action::save:
            std::cout << "Saving to file.\n";
            saveToFile(Constants::saveFilename);
            break;

        }
    }
    else {
        std::cout << "Invalid command.\n";
    }  
    std::cout << "\n";
}


void ChessGame::runGameLoop() {
    bool active = true;
    Command cmd;
    do { 
        board.printToConsole(pActiveChessPiece);
        showMenu();
        cmd = promptForCommand();
        handleCommand(cmd);       
    } while (cmd.action != Action::quit);

    std::cout << "Exiting game.\n";
}



bool ChessGame::setActiveChessPiece(const ColRowPair& crPair) {
    // TODO: Steps:
    //   -ensure the row/col is valid (if not: error message & return false)
    if (!board.Chessboard::isColRowValid(crPair)) {
        std::cout << "Error: row/col invalid";
        return false;
    }
    //   -convert col/row to point
    Point crPoint = board.Chessboard::convertColRowToPoint(crPair);

    //   -ensure the point is valid (if not: error message & return false)
    if (!board.isValidPoint(crPoint)) {
        std::cout << "Error: Point invalid." << "\n";
        return false;
    }

    //   -ensure the content is a GameboardItem (if not: error message & return false)
    GameboardItem* pGameboardItem = dynamic_cast<GameboardItem*>(board.getContent(crPoint));
    if (!pGameboardItem) {
        std::cout << "Error: Content isn't GameboardItem*." << "\n";
        return false;
    }
    
    ////   -ensure the content is a chess piece (if not: error message & return false)
    ChessPiece* pChessPiece = dynamic_cast<ChessPiece*>(board.getContent(crPoint));
    if (!pChessPiece) {
        std::cout << "Error: Content isn't ChessPiece*." << "\n";
        return false;
    }

    //   -update pActiveChessPiece to point to the chess piece (output a confirmation message & return true)
    pActiveChessPiece = dynamic_cast<ChessPiece*>(board.Gameboard::getContent(crPoint));

    return true;
}

bool ChessGame::moveActiveChessPiece(const ColRowPair& crPair) {
    // TODO: Steps:    
    //   -ensure there's an active chess piece (if not: error msg & return false)
    if (!pActiveChessPiece) {
        std::cout << "Error: no active chess piece";
        return false;
    }

    //   -convert col/row pair to point (if point invalid: error message & return false)
    Point crPoint = board.Chessboard::convertColRowToPoint(crPair);

    if (!board.isValidPoint(crPoint)) {
        std::cout << "Error: Point invalid." << "\n";
        return false;
    }

    //   -check if the point is a valid move for the active chess piece (if not: error message & return false)
    bool isMoveValid = false;
    for (Point move : pActiveChessPiece->getValidMoves()) {
        if (move == crPoint) {
            isMoveValid = true;
        }
    }
    if (!isMoveValid) {
        std::cout << "Error: Move invalid." << "\n";
        return false;
    }
    //   -check if there is a chess piece at the point, if so, capture it (delete it & output message)
    ChessPiece* pChessPiece = dynamic_cast<ChessPiece*>(board.getContent(crPoint));
    if (pChessPiece) {
        delete pChessPiece;
        pChessPiece = nullptr;
        std::cout << "Captured chess piece" << "\n";
    }

    //   -remove the active piece from its current position on the board (set the board content to nullptr)
    board.setContent(pActiveChessPiece->getPosition(), nullptr);

    
    //   -set the board content at the point to be the active chess piece & return true
    board.setContent(crPair, pActiveChessPiece);
    return true;
}


void ChessGame::saveToFile(const char* filename)
{
    std::ofstream saveFile(filename);
    if (saveFile) {
        saveFile << board.toString();   
        saveFile.close();
    }
    else {
        std::cout << "Error writing to savefile.\n";
    }   
}

