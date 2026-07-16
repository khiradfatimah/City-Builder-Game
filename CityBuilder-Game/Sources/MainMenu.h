#pragma once

#include<iostream>
#include<SFML/Graphics.hpp> 
#include<vector>
#include<string>

class MainMenu
{
private:
	bool isPlayHovered;
	bool isQuitHovered;

public:
	sf::Texture menuTexture;
	sf::Sprite menuSprite;

	sf::Font titleFont;
	sf::Text titleText;
	sf::Texture buttonTexture;
	sf::Sprite playSprite;
	sf::Sprite quitSprite;

public:
	MainMenu();
	bool LoadMenuBG();
	bool TitleGame();
	bool Load();
	void Update(sf::Vector2f mousePosition);
	void Draw(sf::RenderWindow& window);
	bool isPlayPressed(sf::Vector2f mousePosition);
	bool isQuitPressed(sf::Vector2f mousePosition);
};

