#pragma once
class Gameboard;


class GameboardItem {
protected:
	Point position;
	const Gameboard& board;

public:

	// Constructor
	GameboardItem(const Gameboard& board) : board(board) {}

	// Destructor
	virtual ~GameboardItem() {}

	// Return current position
	Point getPosition() const { return position; }

	// Set current position
	void setPosition(const Point& p) { position = p; }

	// Return the char that represents a piece on the board
	virtual char getDisplayChar() const = 0;


};