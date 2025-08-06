#pragma once
#include <iostream>
#include <vector>
#include "Point.h"
#include "GameboardItem.h"
#include "Gameboard.h"
#include "Blocker.h"


class ChessPiece : public GameboardItem {
public:

	// Constructor
	ChessPiece(const Gameboard& board) : GameboardItem(board) {}

	// Return a vector of valid moves a ChessPiece can make
	virtual std::vector<Point> getValidMoves() const = 0;

	// Determine if a move is valid or not
	bool isValidMove(const Point& p) const;

	// Using the selected ChessPiece offsets, function will return a vector of valid moves
	std::vector<Point> convertOffsetsToValidMoves(const std::vector<Point>& offsets) const ;
};
