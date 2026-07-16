#pragma once

#include<SFML/Graphics.hpp>  //external library for graphics
#include<SFML/System.hpp>
#include<SFML/Window.hpp>

#include"Tile.h"

using namespace sf;

class Map : public Drawable, public Transformable
{
private:
	Texture tilesheetTexture;
	Sprite sprite;

	int tileWidth;
	int tileHeight;

	int totalTilesX=0;
	int totalTilesY=0;

	VertexArray m_vertices;
	std::vector<int> tilesArray;

	std::vector<Tile> tiles;

public:

	Map();
	~Map();

	void Initialize();
	bool Load(const std::string& tileset, Vector2u tileSize, const std::vector<int>& tilesArray, unsigned int width, unsigned int height);
	void Update();
	bool isTilePassable(int x, int y);
	void draw(RenderTarget& target, RenderStates states) const;

	int getTileWidth();
	int getTileHeight();

};

