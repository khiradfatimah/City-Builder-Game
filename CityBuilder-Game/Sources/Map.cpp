#include "Map.h"
#include <iostream>
#include <vector>

using namespace std;

Map::Map()
    : tileWidth(32), tileHeight(32), totalTilesX(0), totalTilesY(0)
{
}

Map::~Map()
{
}

void Map::Initialize()
{
}

bool Map::Load(const std::string& tileset, Vector2u tileSize, const std::vector<int>& tilesArray, unsigned int width, unsigned int height) {
    // Load the tilesheet texture
    this->tilesArray = tilesArray;
    std::cout << "Loaded tiles array size: " << this->tilesArray.size() << std::endl;

    if (!tilesheetTexture.loadFromFile("Assets/World/City/terrain_tiles_v2.png")) {
        std::cout << "\nTilesheet image failed to load...!" << std::endl;
        return false;
    }

    // Populate the tiles vector
    tiles = {
     {74, true}, {108, true}, {118, true}, {119, true}, {38, true},
     {44, true}, {45, true}, {51, true}, {54, true}, {55, true},
     {56, true}, {64, true}, {65, true}, {66, true}, {8, false},
     {11, false}, {15, false}, {16, false}, {17, false}, {18, false},
     {27, false}, {28, true}, {68, false}, {69, false}, {46, true} 
    };

    // Set up the vertex array for rendering
    m_vertices.setPrimitiveType(PrimitiveType::Quads);
    m_vertices.resize(static_cast<size_t>(width) * height * 4);

    // Splitting each tile square into 4 vertices
    for (unsigned int i = 0; i < width; i++) {
        for (unsigned int j = 0; j < height; j++) {
            const int tileNumber = tilesArray[i + j * width]; // Use the tile ID from the array

            // Find position in the tilesheet
            const int tu = tileNumber % (tilesheetTexture.getSize().x / tileSize.x);
            const int tv = tileNumber / (tilesheetTexture.getSize().x / tileSize.x);

            Vertex* quad = &m_vertices[(i + j * width) * 4];

            // Defining the 4 vertices of each tile
            quad[0].position = Vector2f(i * tileSize.x, j * tileSize.y);
            quad[1].position = Vector2f((i + 1) * tileSize.x, j * tileSize.y);
            quad[2].position = Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);
            quad[3].position = Vector2f(i * tileSize.x, (j + 1) * tileSize.y);

            // Defining the 4 matching texture coordinates
            quad[0].texCoords = Vector2f(tu * tileSize.x, tv * tileSize.y);
            quad[1].texCoords = Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
            quad[2].texCoords = Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
            quad[3].texCoords = Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
        }
    }

    std::cout << "\nTilesheet image loaded..!" << std::endl;
    sprite.setTexture(tilesheetTexture);
    sprite.setScale(8, 8);
    return true;
}

void Map::Update()
{
}

bool Map::isTilePassable(int x, int y) {
    int width = 25; //width of level
    int index = x + y * width;

    // Check if the index is within bounds of the tilesArray
    if (index >= 0 && index < tilesArray.size()) {
        int tileID = tilesArray[index]; // Get the tile ID from the tilesArray
        // Now find the tile in the tiles vector
        for (const auto& tile : tiles) {
            if (tile.tileID == tileID) {
                std::cout << "Checking tile at (" << x << ", " << y << ") with index " << index
                    << " - Tile ID: " << tileID << " - Passable: " << tile.isPassable << std::endl;
                return tile.isPassable; // Return the passability of the tile
            }
        }
        std::cout << "Tile ID " << tileID << " not found in tiles vector." << std::endl;
    }
    else {
        std::cout << "Index " << index << " is out of bounds." << std::endl;
    }
    return false; // Out of bounds or tile not found
}

void Map::draw(RenderTarget& target, RenderStates states) const
{
    // Apply transform
    states.transform *= getTransform();

    // Apply tile texture
    states.texture = &tilesheetTexture;

    // Draw vertex array
    target.draw(m_vertices, states);
}

int Map::getTileWidth()
{
    return tileWidth;
}

int Map::getTileHeight()
{
    return tileHeight;
}