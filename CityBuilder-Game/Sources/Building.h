#pragma once

#include<SFML/Graphics.hpp>
#include<iostream>

#include"Resources.h"
#include"SelectedBuilding.h"
#include"Map.h"

class Building
{
private:
	sf::Texture house_1Texture;
	sf::Texture house_2Texture;
	sf::Texture tree_Texture;
	sf::Texture bush_Texture;
	sf::Texture flower_Texture;
	sf::Sprite house_1Sprite;
	sf::Sprite house_2Sprite;
	sf::Sprite tree_Sprite;
	sf::Sprite bush_Sprite;
	sf::Sprite flower_Sprite;
	sf::Sprite draggingSprite;

	std::vector<sf::Sprite> placedSprites;

	Resources& resources;
	SelectedBuilding selectedbuilding;
	Map& map;

	bool isHouse_1Hovered, isHouse_2Hovered, isBushHovered, isTreeHovered, isFlowerHovered;

public:
	Building(Resources& res, Map& mapRef) : resources(res), map(mapRef) {};
	void Initialize();
	bool LoadHouse();
	bool LoadObjects();
	bool LoadIcons();
	void UpdateIcons(sf::Vector2f mousePosition);
	bool IsTileValid(sf::Vector2f position);
	bool PlaceOnMap(sf::Vector2f mousePosition, sf::Event iconEvent);
	void Draw(sf::RenderWindow& window);
	bool CollisionWithSprites(sf::FloatRect& playerBounds);
};

