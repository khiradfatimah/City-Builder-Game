# City Builder Simulator

A 2D city-building game written in C++ using [SFML](https://www.sfml-dev.org/) for graphics, input, and audio.

## Features

- Tile-based map with a custom level layout
- Player-driven building placement system
- Main menu screen
- Resource management
- Custom sprites, fonts, and sound effects

## Project Structure

```
CityBuilder-Game/
├── CityBuilder-Game/
│   ├── Sources/
│   │   ├── main.cpp          # Entry point
│   │   ├── Player.h/.cpp     # Player state and controls
│   │   ├── Map.h/.cpp        # Tile map handling
│   │   ├── Building.h/.cpp   # Building placement logic
│   │   ├── Resources.h/.cpp  # Resource/economy management
│   │   ├── MainMenu.h/.cpp   # Main menu screen
│   │   ├── Tile.h
│   │   └── SelectedBuilding.h
│   ├── Assets/
│   │   ├── Buttons/          # UI textures
│   │   ├── Fonts/            # Custom fonts
│   │   ├── Player/            # Player textures & SFX
│   │   └── World/             # Building & city tile textures
│   └── CityBuilder-Game.vcxproj
└── dependencies/              # SFML (not included — see setup below)
```

## Requirements

- Windows with Visual Studio 2022 (or later)
- [SFML 2.6.2](https://www.sfml-dev.org/download/sfml/2.6.2/), Visual C++ 17, 64-bit build

## Setup

1. Clone the repository:
   ```
   git clone https://github.com/khiradfatimah/City-Builder-Game
   ```
2. Download **SFML 2.6.2 (Visual C++ 17, 64-bit)** from the [official SFML downloads page](https://www.sfml-dev.org/download/sfml/2.6.2/).
3. Extract it into a `dependencies/` folder in the project root, so you end up with:
   ```
   dependencies/SFML-2.6.2-windows-vc17-64-bit/SFML-2.6.2/
   ```
4. Open `CityBuilder-Game.sln` in Visual Studio.
5. Make sure the project's Include/Library directories point to the SFML `include/` and `lib/` folders, and that the required `.dll` files (from SFML's `bin/` folder) are copied next to the built `.exe`.
6. Build and run (Debug or Release, x64).

## Controls

- **W / A / S / D** — move the player/character
- **Mouse click** — select a building (house, flower, bush, or tree) from the menu, then click on the map to place it
