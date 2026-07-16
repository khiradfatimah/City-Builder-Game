#include "Player.h"
#include <iostream>
using namespace std;

void Player::Initialize()
{
}

void Player::Load()
{
    if (texture.loadFromFile("Assets/Player/Textures/character-2.png")) {
        cout << "\nPlayer image loaded..!" << endl;
        sprite.setScale(2.5, 2.5);
        sprite.setTexture(texture);

        int texture = 6;
        int YIndex = 5;
        sprite.setTextureRect(IntRect(texture, YIndex * 24, 24, 24));
    }
    else {
        cout << "\nPlayer image failed to load...!" << endl;
    }
}

void Player::Update()
{
    // Character animation and movements
    int texture = 6;
    Vector2f position = sprite.getPosition();
    Vector2f movement(0, 0);
    const float speed = 2.0f; // Define a speed for the player

    if (Keyboard::isKeyPressed(Keyboard::W)) {
        int YIndex = 4;
        texture = (int)sprite.getPosition().y / 35 % 5;
        texture = texture * 24;
        sprite.setTextureRect(IntRect(texture, YIndex * 24, 24, 24));
        movement.y -= speed; // Move up
    }
    if (Keyboard::isKeyPressed(Keyboard::A)) {
        int YIndex = 7;
        texture = (int)sprite.getPosition().x / 35 % 5;
        texture = texture * 24;
        sprite.setTextureRect(IntRect(texture, YIndex * 24, 24, 24));
        movement.x -= speed; // Move left
    }
    if (Keyboard::isKeyPressed(Keyboard::S)) {
        int YIndex = 5;
        texture = (int)sprite.getPosition().y / 35 % 5;
        texture = texture * 24;
        sprite.setTextureRect(IntRect(texture, YIndex * 24, 24, 24));
        movement.y += speed; // Move down
    }
    if (Keyboard::isKeyPressed(Keyboard::D)) {
        int YIndex = 6;
        texture = (int)sprite.getPosition().x / 35 % 5;
        texture = texture * 24;
        sprite.setTextureRect(IntRect(texture, YIndex * 24, 24, 24));
        movement.x += speed; // Move right
    }

    Vector2f newPosition = position + movement;

    // Check bounds
    if (newPosition.x < 0)
        newPosition.x = 0;
    if (newPosition.x + sprite.getGlobalBounds().width > 800)
        newPosition.x = 800 - sprite.getGlobalBounds().width;
    if (newPosition.y < 0)
        newPosition.y = 0;
    if (newPosition.y + sprite.getGlobalBounds().height > 480)
        newPosition.y = 480 - sprite.getGlobalBounds().height;

    // Check if the new position is passable
    int tileX = static_cast<int>(newPosition.x / map.getTileWidth());
    int tileY = static_cast<int>(newPosition.y / map.getTileHeight());

    if (map.isTilePassable(tileX, tileY)) {
        sf::FloatRect newBounds = sprite.getGlobalBounds();
        newBounds.left = newPosition.x;
        newBounds.top = newPosition.y;

        if (!building.CollisionWithSprites(newBounds)) {
            sprite.setPosition(newPosition);
        }
        else {
            std::cout << "\nCollision with placed sprites detected..!" << std::endl;
        }
    }
    else {
        std::cout << "Tile at (" << tileX << ", " << tileY << ") is not passable." << std::endl;
    }
}

bool Player::isPassable() {
    // get the player's current position
    Vector2f position = sprite.getPosition();

    // calculate x and y
    int tileX = static_cast<int>(position.x / map.getTileWidth());
    int tileY = static_cast<int>(position.y / map.getTileHeight());

    // check if the tile is passable
    return map.isTilePassable(tileX, tileY);
}

void Player::Draw(RenderWindow& window)
{
    window.draw(sprite);
}