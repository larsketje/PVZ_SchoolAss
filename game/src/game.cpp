#include "game.h"
#include <iostream>

using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitializeTextures();
	InitializeGrid();
}

// Draw your game objects here.
void Draw()
{
	DrawBackground();
	DrawGrid();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	
}

// Delete textures and free other resources here.
void End()
{
	DeleteTextures();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{

}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
	if (key == SDLK_i)
	{
		PrintGameInfo();
	}
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
	
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
}
#pragma endregion inputHandling

#pragma region myFunctionDefinitions
void InitializeTextures()
{
	std::string backgroundFilePath{ "./PVZ_background.png" };
	bool hasLoadedBackgroundTexture{ TextureFromFile(backgroundFilePath, g_Background) };
	if (!hasLoadedBackgroundTexture) {
		std::cout << "Error loading texture: " << hasLoadedBackgroundTexture << "\n";
	}
	std::cout << g_Background.width / 2 << "|" << g_Background.height / 2;
}
void DeleteTextures()
{
	DeleteTexture(g_Background);
}
void PrintGameInfo()
{
	std::cout
		<< "\n--------- 2D GridGame - PVZ ---------\n"
		<< "This is a remake of pvz. A tower defense where you have to defend your home with plants.\n"
		<< "You can click and drag plants if you have enough suns to purchase them.\n"
		<< "Don't let the zombies get to your house!"
		<< "Overview of plants:\n"
		<< "";
}

void DrawBackground()
{
	const float topDst{ 0.f };
	const float leftDst{ 0.f };
	const Rectf dstRect{
		leftDst,
		topDst,
		g_Background.width / 2,
		g_Background.height / 2
	};
	DrawTexture(g_Background, dstRect);
}

void InitializeGrid()
{
	const float offsetX{ 210.f };
	const float offsetY{ 60.f };
	const float gridHeight{ 410.f };                       
	const float rectHeight{ gridHeight / g_MaxRows }; 

	for (int row{}; row < g_MaxRows; ++row)
	{
		const float top{ offsetY + rectHeight * row };
		float left{ offsetX };
		for (int col{}; col < g_MaxCols; ++col)
		{
			const float width{ g_ArrTileWidth[col] };
			g_ArrTile[g_MaxCols * row + col].rect = Rectf{ left, top, width, rectHeight };
			left += width;
		}
	}
}
void DrawGrid()
{
	const float rectSize{ 100.f };
	for (int row{}; row < g_MaxRows; ++row) {
		const float top{ rectSize * row };
		for (int col{}; col < g_MaxCols; ++col) {
			const float left{ rectSize * col };
			const int idx{ row * g_MaxCols + col };
			DrawRect(g_ArrTile[idx].rect);
		}
	}
}
#pragma endregion