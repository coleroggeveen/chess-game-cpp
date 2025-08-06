#pragma once
#include <iostream>


class ISerializable {
public:
	// Convert board state to a string
	virtual std::string toString() = 0;

	// Destrcutor
	virtual ~ISerializable() {}
};
