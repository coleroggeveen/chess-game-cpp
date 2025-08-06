#include "Point.h"
#include <iostream>
#include <sstream>


Point::Point() 
	: x{ 0 }, y{ 0 } {

}

Point::Point(int x, int y) 
	: x{ x }, y{ y } {

}

void Point::setXY(int x, int y) {
	Point::setX(x);
	Point::setY(y);
}

void Point::swapXY() {
	int x = Point::getX();
	int y = Point::getY();
	this->x = y;
	this->y = x;
}

void Point::multiplyX(const int factor) {
	x = x * factor;
}

void Point::multiplyY(const int factor) {
	y = y * factor;
}

std::string Point::toString() const {
	std::stringstream string;
	string << "[" << x << "," << y << "]";
	return string.str();
}

Point Point::operator+(const Point& p) const {
	return Point((x + p.x), (y + p.y));
}

bool operator==(const Point& p1, const Point& p2) {
	return (p1.getX() == p2.getX() && p1.getY() == p2.getY());
}

std::ostream& operator<<(std::ostream& out, const Point& p) {
	out << "[" << p.getX() << "," << p.getY() << "]";
	return out;
}