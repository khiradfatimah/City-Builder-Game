#pragma once

#include<SFML/Graphics.hpp>
#include<iostream>

class Resources
{
private:
	sf::Font resourcesFont;
	sf::Text moneyText;
	int money;
	
public:
	Resources();
	void Initialize();
	bool Load();
	void Update();
	void AddMoney(int amount);
	void DeductMoney(int amount);
	int GetMoney()const;
	void Draw(sf::RenderWindow& window);
};

