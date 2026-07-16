#include "MainMenu.h"

MainMenu::MainMenu()
{
	isPlayHovered = false;
	isQuitHovered = false;

	TitleGame();
	LoadMenuBG();
}

bool MainMenu::LoadMenuBG()
{
	if (!menuTexture.loadFromFile("Assets/Buttons/Background.jpeg")) {
		std::cout << "\nFailed to load Menu Background...!" << std::endl;
		return false;
	}

	menuSprite.setTexture(menuTexture);
	menuSprite.setTextureRect(sf::IntRect(0 * 100, 0 * 100, 800, 480));
	menuSprite.setPosition(0, 0);

	return false;
}

bool MainMenu::TitleGame()
{
	if (!titleFont.loadFromFile("Assets/Fonts/superorange/SuperOrange.ttf")) {
		std::cout << "\nFailed to load font...!" << std::endl;
		return false;
	}

	titleText.setFont(titleFont);
	titleText.setString("CITY BUILDER GAME");
	titleText.setCharacterSize(50);
	titleText.setFillColor(sf::Color::White);
	titleText.setOutlineColor(sf::Color::Black);
	titleText.setOutlineThickness(1);
	titleText.setStyle(sf::Text::Bold);
	titleText.setPosition(180, 80);

	return false;
}

bool MainMenu::Load()
{
	if (!buttonTexture.loadFromFile("Assets/Buttons/Buttons.png")) {
		std::cout << "\nFailed to load image for buttons...!" << std::endl;
		return false;
	}
	
	//play option
	playSprite.setTexture(buttonTexture);
	playSprite.setTextureRect(sf::IntRect(2 * 48, 0 * 16, 48, 16));
	playSprite.setPosition(330,220);

	//quit option
	quitSprite.setTexture(buttonTexture);
	quitSprite.setTextureRect(sf::IntRect(10 * 48, 0 * 16, 48, 16));
	quitSprite.setPosition(330,320);

	return true;
}

void MainMenu::Update(sf::Vector2f mousePosition)
{
	//get value for the bounding box if it is within the button sprites
	isPlayHovered = playSprite.getGlobalBounds().contains(mousePosition);
	isQuitHovered = quitSprite.getGlobalBounds().contains(mousePosition);

	//if mouse is hovered, it should seem a little enlarged......HOPEFULLY
	if (isPlayHovered) {
		playSprite.setScale(2.7f,2.7f);
	}
	else {
		playSprite.setScale(2.5f, 2.5f);
	}

	if (isQuitHovered) {
		quitSprite.setScale(2.7f, 2.7f);
	}
	else {
		quitSprite.setScale(2.5f, 2.5f);
	}
}

void MainMenu::Draw(sf::RenderWindow& window)
{
	window.draw(menuSprite);
	window.draw(titleText);
	window.draw(playSprite);
	window.draw(quitSprite);
}

bool MainMenu::isPlayPressed(sf::Vector2f mousePosition)
{
	return isPlayHovered && sf::Mouse::isButtonPressed(sf::Mouse::Left);
}

bool MainMenu::isQuitPressed(sf::Vector2f mousePosition)
{
	return isQuitHovered && sf::Mouse::isButtonPressed(sf::Mouse::Left);
}

