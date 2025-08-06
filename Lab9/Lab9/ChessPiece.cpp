#include "ChessPiece.h"


bool ChessPiece::isValidMove(const Point& p) const {
	if (!board.isValidPoint(p)) {
		return false;
	}
	GameboardItem* pContent = board.getContent(p);
	Blocker* pBlocker = dynamic_cast<Blocker*>(pContent);
	
	if (pBlocker) {
		return false;
	}

	return true;

}

std::vector<Point> ChessPiece::convertOffsetsToValidMoves(const std::vector<Point>& offsets) const {
	std::vector<Point> validMoves{};
	for (int i = 0; i < offsets.size(); i++) {
		Point position = GameboardItem::getPosition() + offsets[i];
		if (isValidMove(position)) {
			validMoves.push_back(position);
		}
	}
	return validMoves;

}