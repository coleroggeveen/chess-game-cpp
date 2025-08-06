#include "Point.h"
#include <vector>
#include "Gameboard.h"
#include <iostream>
#include <iomanip>
#include <cassert>
#include "GameboardItem.h"


Gameboard::Gameboard() {
	for (int y = 0; y < MAX_Y; ++y) {
		for (int x = 0; x < MAX_X; ++x) {
			grid[y][x] = nullptr;
		}
	}
}

Gameboard::~Gameboard() {
	for (int y = 0; y < MAX_Y; ++y) {
		for (int x = 0; x < MAX_X; ++x) {
			delete grid[y][x];
			grid[y][x] = nullptr;
		}
	}
}

void Gameboard::printToConsole() const{
	for (int y = 0; y < MAX_Y; y++) {
		for (int x = 0; x < MAX_X; x++) {
			if (grid[y][x] == nullptr) {
				std::cout << std::setw(2) << ".";
			}
			else {
				std::cout << std::setw(2) << grid[y][x]->getDisplayChar();
			}
		}
		std::cout << "\n";
	}
	std::cout << "\n";
}

GameboardItem* Gameboard::getContent(const Point& p) const {
	assert(isValidPoint(p) && "getContent([point]) invalid point");
	return grid[p.getY()][p.getX()];
}

void Gameboard::setContent(const Point& point, GameboardItem* content) {
	if (isValidPoint(point)) {
		grid[point.getY()][point.getX()] = content;
		if (content) {
			content->setPosition(point);
		}
	}
}

bool Gameboard::isValidPoint(const Point& object) const {
	int x = object.getX();
	int y = object.getY();

	if (x >= 0 && x < MAX_X && y >= 0 && y < MAX_Y) {
		return true;
	}
	else {
		return false;
	}

}
