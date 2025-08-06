#pragma once
#include "ChessPiece.h"
#include <vector>

class King : public ChessPiece {
public:

	// Constructor
	King (Gameboard& board) : ChessPiece(board) {}

	// Destructor
	~King() override {}

	// Returns a vector of valid moves this ChessPiece can make
	std::vector<Point> getValidMoves() const override {
		std::vector<Point> offsets{ {-1,-1}, {0,-1}, {1,-1}, {1,0}, {1,1}, {0,1}, {-1,1}, {-1,0} };
		return convertOffsetsToValidMoves(offsets);
	}

	// Returns the char 'K', used for displaying a King on the board
	char getDisplayChar() const override { return 'K'; }
};

class Knight : public ChessPiece {

public:

	// Constructor
	Knight(Gameboard& board) : ChessPiece(board) {}

	// Destructor
	~Knight() override {}

	// Returns a vector of valid moves this ChessPiece can make
	std::vector<Point> getValidMoves() const override { 
		std::vector<Point> offsets{ {-2,-1}, {-1,-2}, {1,-2}, {2,-1}, {2,1}, {1,2}, {-1,2}, {-2,1} };
		return convertOffsetsToValidMoves(offsets); 
	}

	// Returns a char 'k', used for displaying a Knight on the board
	char getDisplayChar() const override { return 'k'; }
};
