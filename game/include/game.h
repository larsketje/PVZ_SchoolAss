#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "DAE11E Milan van Dommelen ,DAE12E Livyns Lars - 2DGridGame" };
float g_WindowWidth{ 850.f };
float g_WindowHeight{ 491.f };

#pragma endregion gameInformation

#pragma region myStructs
struct Sprite
{
    utils::Texture texture;
    int frames;
    int cols;
    float frameTime;
    int currentFrame;
    float accumulatedTime;
};
struct Projectile {
    Sprite sprite;
    int dmg;
};
struct Plant {
    Sprite sprite;
    Projectile projectile;
    Point2f topLeft;
    int health;
    int sunProductivity;
};
struct Zombie {
    Sprite sprite;
    int health;
    int dmg;
    int speed;
};
struct Tile {
    Rectf rect;
    Plant plant;
    Zombie zombie;
};
#pragma endregion

#pragma region myVariables
utils::Texture g_Background{};

Sprite g_HotBar;
Sprite g_PeaShooter;
Sprite g_Sunflower;
Sprite g_Wallnut;
Sprite g_Zombie;

const int g_MaxUniquePlants{ 5 };
Plant g_ArrUniquePlants[g_MaxUniquePlants]{};

const int g_MaxRows{ 5 };
const int g_MaxCols{ 9 };
const float g_ArrTileWidth[g_MaxCols]{ 70.f, 60.f, 70.f, 65.f, 75.f, 60.f, 65.f, 70.f, 65.f };
Tile g_ArrTile[g_MaxRows * g_MaxCols]{};
Tile g_ArrHotBarTile[g_MaxUniquePlants]{};
#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations
//extra functions
void InitializeTextures();
void DeleteTextures();
void PrintGameInfo();

//grid
void InitializeGrid();
void DrawGrid();

//background
void DrawBackground();

//hotbar
void InitializeHotBarGrid();
void DrawHotBarGrid();
void DrawHotBar();

//plant features
void InitializePeaShooter();
void InitializeSunflower();
void InitializeWallnut();

void DrawPeaShooter();
void DrawSunflower();
void DrawWallnut();

void UpdatePeaShooter(float elapsedSec);
void UpdateSunflower(float elapsedSec);
void UpdateWallnut(float elapsedSec);
#pragma endregion
