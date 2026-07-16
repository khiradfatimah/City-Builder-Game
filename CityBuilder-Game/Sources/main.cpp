#include<iostream>
#include<SFML/Graphics.hpp>  //external library for graphics
#include<SFML/System.hpp>
#include<SFML/Window.hpp>

#include"Player.h"
#include"Map.h"
#include"MainMenu.h"
#include"Building.h"
#include"Resources.h"

using namespace std;
using namespace sf;

int main() {
	   //----------------------------------------------INITIALIZE-----------------------------------------------------------
	//ContextSettings settings;
	//settings.antialiasingLevel = 8;

	RenderWindow window(VideoMode(800, 480), "City Builder Simulator", Style::Default);

	Map map;
	RenderStates states;
	MainMenu menu;
	Resources resource;
	Building building(resource, map);
	Player player(map, building);

	map.Initialize();
	resource.Initialize();

	player.Load();
	menu.Load();
	resource.Load();
	building.LoadHouse();
	building.LoadObjects();
	building.LoadIcons();

	std::vector<int> level= {
	   44, 45, 45, 45, 45, 45, 38, 28, 55, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 38, 28, 45, 45, 46,
	   54, 119, 55, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 56,
	   54, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 55, 51, 51, 51, 51, 51, 51, 51, 56,
	   54, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 56,
	   54, 51, 51, 51, 51, 51, 108, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 55, 51, 56,
	   54, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 56,
	   54, 38, 28, 51, 51, 51, 51, 51, 51, 51, 55, 51, 51, 51, 51, 51, 51, 51, 51, 38, 28, 51, 51, 51, 56,
	   54, 51, 51, 51, 51, 51, 51, 51, 51, 118, 51, 51, 51, 51, 51, 51, 51, 51, 55, 65, 65, 65, 65, 65, 66,
	   54, 55, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 55, 51, 51, 51, 56, 8, 11, 15, 11, 68, 16,
	   54, 51, 65, 65, 65, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 56, 8, 69, 11, 11, 11, 16,
	   64, 66, 153, 153, 153, 54, 118, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 56, 8, 11, 11, 11, 15, 16,
	   153, 153, 153, 153, 153, 54, 118, 51, 51, 51, 51, 51, 51, 118, 51, 51, 51, 51, 56, 18, 18, 18, 18, 18, 16,
	   153, 153, 153, 153, 153, 54, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 51, 55, 45, 45, 45, 45, 46, 17,
	   153, 44, 45, 45, 45, 38, 28, 51, 51, 51, 51, 51, 118, 51, 51, 51, 51, 51, 51, 51, 118, 38, 28, 56, 17,
	   74, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 65, 66, 27,
	};

	if (!map.Load("terrain_tiles_v2.png", { 32, 32 }, level, 25, 15)) 
		return -1;


	    //----------------------------------------------INITIALIZE-----------------------------------------------------------

	
	    //----------------------------------------------LOAD-----------------------------------------------------------
	
	bool inMenu = true;
        //----------------------------------------------UPDATE-----------------------------------------------------------

	//main game loop
	while (window.isOpen())
	{
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}
		    sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
			building.PlaceOnMap(mousePosition, event);


		if (inMenu) {
			menu.Update(mousePosition);
				if (menu.isPlayPressed(mousePosition)) {
					inMenu = false;
				}
			if (menu.isQuitPressed(mousePosition)) {
				window.close();
			}
		}
	    else {
			player.Update();
			map.Update();
			resource.Update();
			building.UpdateIcons(mousePosition);
			building.PlaceOnMap(mousePosition, event);
		}
		//----------------------------------------------UPDATE-----------------------------------------------------------

	    //----------------------------------------------LOAD-----------------------------------------------------------


		//----------------------------------------------DRAW-----------------------------------------------------------
		window.clear(Color::Black);//clear old frame with a black background
		if (inMenu) {
		menu.Draw(window);
		}
		else {
			map.draw(window, states);
			player.Draw(window);
			resource.Draw(window);
			building.Draw(window);
		}
		window.display();
		//----------------------------------------------DRAW---------------------------------------------------------- -

	}
	return 0;
}