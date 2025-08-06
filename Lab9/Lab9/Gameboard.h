#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include <vector>
#include "Point.h"
class GameboardItem;

class Gameboard
{
	friend class TestSuite;

public:
	// CONSTANTS
	static const int MAX_X = 8;		// gameboard x dimension
	static const int MAX_Y = 8;		// gameboard y dimension


private:
	// MEMBER VARIABLES -------------------------------------------------

	// the gameboard - a grid of X and Y offsets.  
	//  ([0][0] is top left, [MAX_Y-1][MAX_X-1] is bottom right) 
	GameboardItem* grid[MAX_Y][MAX_X];


	
public:	
	// METHODS -------------------------------------------------

	// Constructor
	Gameboard();

	// Destructor
	~Gameboard();

	// get the content at a given point 
	// assert the point is valid (use isValidPoint())
	// - param 1: a Point (the XY of the content weant to retrieve)
	// - return: an int, the content from the grid at the specified point 
	GameboardItem* getContent(const Point& p) const;

	// set the content at a given point (ignore invalid points)
	// - param 1: a Point
	// - param 2: an int representing the content we want to set at this location.
	void setContent(const Point& point, GameboardItem* content);

	// Determine if a given Point is a valid grid location
	// - param 1: a Point object
	// - return: true if the point is a valid grid location, false otherwise
	bool isValidPoint(const Point& object) const;

	void printToConsole() const;
};

#endif /* GAMEBOARD_H */

