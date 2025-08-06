#pragma once
#include <iostream>
#include <vector>
#include "Point.h"
#include "Gameboard.h"
#include "GameboardItem.h"

class Blocker : public GameboardItem {

public:

	// Constructor
	Blocker(Gameboard& board) : GameboardItem(board) {}

	// Return the char '#', used for displaying a blocker on the board
	char getDisplayChar() const override { return '#'; }
};
