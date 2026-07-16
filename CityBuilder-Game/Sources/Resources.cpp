#include "Resources.h"

Resources::Resources() : money(100) {}

void Resources::Initialize() {}

bool Resources::Load() {
    if (!resourcesFont.loadFromFile("Assets/Fonts/swansea/Swansea.ttf")) {
        std::cout << "\nResources font failed to load....!" << std::endl;
    }

    moneyText.setFont(resourcesFont);
    moneyText.setCharacterSize(15);
    moneyText.setFillColor(sf::Color::White);
    moneyText.setPosition(10, 10);
    moneyText.setOutlineThickness(3);

    return true;
}

void Resources::Update() {
    moneyText.setString("MONEY: $" + std::to_string(money));
}

void Resources::AddMoney(int amount) {
    money += amount; // Add money
}

void Resources::DeductMoney(int amount) {
    if (money >= amount) {
        money -= amount; // Deduct the amount from the current money
    } else {
        std::cout << "\nNot Enough Money....!" << std::endl;
    }
}

int Resources::GetMoney() const {
    return money;
}

void Resources::Draw(sf::RenderWindow& window) {
    window.draw(moneyText);
}