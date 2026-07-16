#pragma once

#include<SFML/Graphics.hpp>  //external library for graphics
#include<SFML/System.hpp>
#include<SFML/Window.hpp>

#include"Map.h"
#include"Building.h"

using namespace sf;
class Player
{
private:
	Texture texture;
	Map& map;
	Building& building;

public:
	Sprite sprite;

public:
	Player(Map& mapRef, Building& buildingRef) : map(mapRef) , building(buildingRef){};
	void Initialize();
	void Load();
	void Update();
	bool isPassable();
	void Draw(RenderWindow& window);


};

