#pragma once

#include <iostream>

class Point
{
	friend class TestSuite;
private:
	int x;
	int y;
public:
	// Default constructor [0,0]
	Point();

	// Constructor [x,y]
	Point(int x, int y);

	// Return x
	int getX() const { return x; }

	// Return y
	int getY() const { return y; }

	// Set x
	void setX(int x) { this->x = x; }

	// Set y
	void setY(int y) { this->y = y; }

	// Set x and y
	void setXY(int x, int y);

	// Swap x and y value of a Point
	void swapXY();

	// Multiply x by some factor
	void multiplyX(const int factor);

	// Multiply y by some factor
	void multiplyY(const int factor);

	// Return a string in the form "[x,y]" to represent the state of the Point instance
	std::string toString() const;

	// ------------ OPERATOR OVERLOADS ------------ //

	Point operator+(const Point& p) const;

	friend bool operator==(const Point& p1, const Point& p2);

	friend std::ostream& operator<<(std::ostream& out, const Point& p);

	// -------------------------------------------- //
};


