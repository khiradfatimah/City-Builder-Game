#pragma once
class Tile
{
public:
	int tileID;
	bool isPassable;

public:

	Tile(int tileID, bool isPassable) : tileID(tileID), isPassable(isPassable) {};
};

