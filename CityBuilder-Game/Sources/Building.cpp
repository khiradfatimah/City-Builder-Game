#include "Building.h"


void Building::Initialize()
{
	isHouse_1Hovered = false;
	isHouse_2Hovered = false;
	isBushHovered = false;
	isTreeHovered = false;
	isFlowerHovered = false;
}

bool Building::LoadHouse()
{
	//house type_1 
	if (!house_1Texture.loadFromFile("Assets/World/Buildings/House-3.png")) {
		std::cout << "\nFailed to load house_1 image...!" << std::endl;
		return false;
	}
	house_1Sprite.setTexture(house_1Texture);

	//house type_2
	if (!house_2Texture.loadFromFile("Assets/World/Buildings/House-4.png")) {
		std::cout << "\nFailed to load house_2 image...!" << std::endl;
		return false;
	}
	house_2Sprite.setTexture(house_2Texture);

	return true;;
}

bool Building::LoadObjects()
{
	if (!tree_Texture.loadFromFile("Assets/World/City/Tree.png")) {
		std::cout << "\nFailed to load tree image...!" << std::endl;
		return false;
	}
	tree_Sprite.setTexture(tree_Texture);

	if (!bush_Texture.loadFromFile("Assets/World/City/Bush.png")) {
		std::cout << "\nFailed to load bush image...!" << std::endl;
		return false;
	}
	bush_Sprite.setTexture(bush_Texture);

	if (!flower_Texture.loadFromFile("Assets/World/City/Flowers.png")) {
		std::cout << "\nFailed to load flower image...!" << std::endl;
		return false;
	}
	flower_Sprite.setTexture(flower_Texture);

	return true;
}

bool Building::LoadIcons()
{
	LoadHouse();
	LoadObjects();

	house_1Sprite.setPosition(750,30);
	house_2Sprite.setPosition(750, 80);
	tree_Sprite.setPosition(750, 130);
	bush_Sprite.setPosition(750, 180);
	flower_Sprite.setPosition(750, 230);


	return true;
}

void Building::UpdateIcons(sf::Vector2f mousePosition)
{
	isHouse_1Hovered = house_1Sprite.getGlobalBounds().contains(mousePosition);
	isHouse_2Hovered = house_2Sprite.getGlobalBounds().contains(mousePosition);
	isTreeHovered = tree_Sprite.getGlobalBounds().contains(mousePosition);
	isBushHovered = bush_Sprite.getGlobalBounds().contains(mousePosition);
	isFlowerHovered = flower_Sprite.getGlobalBounds().contains(mousePosition);

	//if mouse is hovered, the icons should seem a little enlarged......HOPEFULLY
	//house 1 icon
	if (isHouse_1Hovered) {
		house_1Sprite.setScale(0.2f, 0.2f);
	}
	else {
		house_1Sprite.setScale(0.18f, 0.18f);
	}
	//house 2 icon
	if (isHouse_2Hovered) {
		house_2Sprite.setScale(0.2f, 0.2f);
	}
	else {
		house_2Sprite.setScale(0.18f, 0.18f);
	}
	//tree icon
	if (isTreeHovered) {
		tree_Sprite.setScale(0.3f, 0.3f);
	}
	else {
		tree_Sprite.setScale(0.25f, 0.25f);
	}
	//bush icon
	if (isBushHovered) {
		bush_Sprite.setScale(0.5f, 0.5f);
	}
	else {
		bush_Sprite.setScale(0.4f, 0.4f);
	}
	//flower icon
	if (isFlowerHovered) {
		flower_Sprite.setScale(0.6f, 0.6f);
	}
	else {
		flower_Sprite.setScale(0.5f, 0.5f);
	}
}

bool Building::IsTileValid(sf::Vector2f position) {
	// Assuming the position is in world coordinates, convert it to tile coordinates
	int tileX = static_cast<int>(position.x / map.getTileWidth());
	int tileY = static_cast<int>(position.y / map.getTileHeight());

	// Use the isTilePassable method from the Map class to check if the tile is valid
	return map.isTilePassable(tileX, tileY);
}

bool Building::PlaceOnMap(sf::Vector2f mousePosition, sf::Event iconEvent)
{
	UpdateIcons(mousePosition);

	static bool isMousePressed = false; // Track the mouse button state
	static bool isDragging = false;

	// Check if the mouse button was pressed
	if (iconEvent.type == sf::Event::MouseButtonPressed && iconEvent.mouseButton.button == sf::Mouse::Left) {
		// Only proceed if the mouse was not already pressed
		if (!isMousePressed) {  
			isMousePressed = true; // Set the state to pressed

			if (isHouse_1Hovered) {
				selectedbuilding = SelectedBuilding::House_1;
				draggingSprite = house_1Sprite;
				isDragging = true; 
			}
			else if (isHouse_2Hovered) {
				selectedbuilding = SelectedBuilding::House_2;
				draggingSprite = house_2Sprite;
				isDragging = true;
			}
			else if (isTreeHovered) {
				selectedbuilding = SelectedBuilding::Tree;
				draggingSprite = tree_Sprite;
				isDragging = true;
			}
			else if (isBushHovered) {
				selectedbuilding = SelectedBuilding::Bush;
				draggingSprite = bush_Sprite;
				isDragging = true;
			}
			else if (isFlowerHovered) {
				selectedbuilding = SelectedBuilding::Flower;
				draggingSprite = flower_Sprite;
				isDragging = true;
			}
		}
	}
	else if (iconEvent.type == sf::Event::MouseButtonReleased && iconEvent.mouseButton.button == sf::Mouse::Left) {
		// Reset the mouse pressed state when the button is released
		isMousePressed = false;

		if (isDragging && selectedbuilding != SelectedBuilding::None) {
			if (IsTileValid(mousePosition)) {
				//deduct money
				resources.DeductMoney(5);
				resources.Update();

				//place the sprite on map
				placedSprites.push_back(draggingSprite);
				placedSprites.back().setPosition(mousePosition);

				//resetting the selected building
				selectedbuilding = SelectedBuilding::None;
				isDragging = false;
				return true; //placement occurred
			}
		}
	}

	return false; // No placement occurred
}

void Building::Draw(sf::RenderWindow& window)
{
	window.draw(house_1Sprite);
	window.draw(house_2Sprite);
	window.draw(tree_Sprite); 
	window.draw(bush_Sprite);
	window.draw(flower_Sprite);

	draggingSprite.setScale(1, 1);

	for (const auto& sprite : placedSprites) {
		window.draw(sprite);
	}

	if (selectedbuilding != SelectedBuilding::None) {
		draggingSprite.setPosition(sf::Vector2f(sf::Mouse::getPosition(window)));
		window.draw(draggingSprite);

		sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		sf::RectangleShape tileHighLight(sf::Vector2f(32, 32));
		if (IsTileValid(mousePosition)) {
			tileHighLight.setFillColor(sf::Color(0, 0, 255, 100)); //blue
		}
		else {
			tileHighLight.setFillColor(sf::Color(255, 0, 0, 100)); //red
		}

		tileHighLight.setPosition(mousePosition);
		window.draw(tileHighLight);
	}
}

bool Building::CollisionWithSprites(sf::FloatRect& playerBounds)
{
	for (const auto& sprite : placedSprites) {
		if (sprite.getGlobalBounds().intersects(playerBounds)) {
			return true; //collision detected
		}
	}

	return false; //no collision
}
