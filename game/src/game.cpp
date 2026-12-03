#include "game.h"
#include <iostream>

using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitializeTextures();

	InitializeGrid();
	InitializeHotBarGrid();

	InitializePeaShooter();
	InitializeSunflower();
	InitializeWallnut();
}

// Draw your game objects here.
void Draw()
{
	DrawBackground();
	//can be removed after enough testing
	DrawGrid();
	DrawHotBarGrid();

	DrawPeaShooter();
	DrawSunflower();
	DrawWallnut();
	DrawHotBar();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
	UpdatePeaShooter(elapsedSec);
	UpdateSunflower(elapsedSec);
	UpdateWallnut(elapsedSec);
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
	if (e.button == SDL_BUTTON_LEFT)
	{
		
	}
}
#pragma endregion inputHandling

#pragma region myFunctionDefinitions
//extra functions
void InitializeTextures()
{
	std::string backgroundFilePath{ "./PVZ_background.png" };
	bool hasLoadedBackgroundTexture{ TextureFromFile(backgroundFilePath, g_Background) };
	if (!hasLoadedBackgroundTexture) {
		std::cout << "Error loading texture: " << hasLoadedBackgroundTexture << "\n";
	}
	std::cout << g_Background.width / 2 << "|" << g_Background.height / 2;

	std::string peaShooterFilePath{ "./PeaShooterSprite.png" };
	bool hasLoadedPeaShooterTexture{ TextureFromFile(peaShooterFilePath, g_PeaShooter.texture) };
	if (!hasLoadedPeaShooterTexture) {
		std::cout << "Error loading texture: " << hasLoadedPeaShooterTexture << "\n";
	}
	g_ArrUniquePlants[0].sprite = g_PeaShooter;

	std::string sunflowerFilePath{ "./SunflowerSprite.png" };
	bool hasLoadedSunflowerTexture{ TextureFromFile(sunflowerFilePath, g_Sunflower.texture) };
	if (!hasLoadedSunflowerTexture) {
		std::cout << "Error loading texture: " << hasLoadedSunflowerTexture << "\n";
	}
	g_ArrUniquePlants[1].sprite = g_Sunflower;

	std::string wallnutFilePath{ "./WallnutSprite.png" };
	bool hasLoadedWallnutTexture{ TextureFromFile(wallnutFilePath, g_Wallnut.texture) };
	if (!hasLoadedWallnutTexture) {
		std::cout << "Error loading texture: " << hasLoadedWallnutTexture << "\n";
	}
	g_ArrUniquePlants[2].sprite = g_Wallnut;

	std::string zombieFilePath{ "./ZombieSprite.png" };
	bool hasLoadedZombieTexture{ TextureFromFile(zombieFilePath, g_Zombie.texture) };
	if (!hasLoadedZombieTexture) {
		std::cout << "Error loading texture: " << hasLoadedZombieTexture << "\n";
	}
}
void DeleteTextures()
{
	DeleteTexture(g_Background);
	DeleteTexture(g_PeaShooter.texture);
	DeleteTexture(g_Sunflower.texture);
	DeleteTexture(g_Wallnut.texture);
	DeleteTexture(g_Zombie.texture);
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

//grid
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

//background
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

//hotbar
void InitializeHotBarGrid()
{
	const float offsetX{ 280.f };
	const float top{ 0.f };
	const int maxCols{ 5 };
	const float tileSizeX{ 65.f };
	const float tileSizeY{ 60.f };

	for (int col{}; col <= maxCols; ++col) {
		const float left{ offsetX + tileSizeX * col };
		g_ArrHotBarTile[col].rect = Rectf{left, top, tileSizeX, tileSizeY};
	}
}
void DrawHotBarGrid()
{
	const int max{ 5 };
	for (int i{}; i <= max; ++i) {
		DrawRect(g_ArrHotBarTile[i].rect);
	}
}
void DrawHotBar()
{
	const float spriteWidth{ 100.f };
	const float spriteHeight{ 100.f };
	const Rectf srcRectAvailable{
		0,
		0,
		spriteWidth,
		spriteHeight
	};
	const Rectf srcRectUnavailable{
		spriteWidth,
		0,
		spriteWidth,
		spriteHeight
	};
	Sprite plantToDraw{};
	Point2f pos{};

	for (int i{}; i < g_MaxUniquePlants; ++i) {
		plantToDraw = g_ArrUniquePlants[i].sprite;
		pos = Point2f{
			g_ArrHotBarTile[i].rect.left,
			g_ArrHotBarTile[i].rect.top
		};
		DrawTexture(plantToDraw.texture, pos, srcRectUnavailable);
	}
}

//plant features
void InitializePeaShooter()
{
	g_PeaShooter.frames = 32;
	g_PeaShooter.cols = 8;
	g_PeaShooter.accumulatedTime = 0.f;
	g_PeaShooter.currentFrame = 0;
	g_PeaShooter.frameTime = 0.1f;
}
void InitializeSunflower()
{
	g_Sunflower.frames = 27;
	g_Sunflower.cols = 9;
	g_Sunflower.accumulatedTime = 0.f;
	g_Sunflower.currentFrame = 0;
	g_Sunflower.frameTime = 0.1f;
}
void InitializeWallnut()
{
	g_Wallnut.frames = 16;
	g_Wallnut.cols = 4;
	g_Wallnut.accumulatedTime = 0.f;
	g_Wallnut.currentFrame = 0;
	g_Wallnut.frameTime = 0.1f;
}

void DrawPeaShooter()
{
	const int nrRows{ g_PeaShooter.frames / g_PeaShooter.cols };
	const float spriteWidth{ g_PeaShooter.texture.width / g_PeaShooter.cols };
	const float spriteHeight{ g_PeaShooter.texture.height / nrRows };

	const Rectf srcRect
	{
		g_PeaShooter.currentFrame * spriteWidth,
		spriteHeight,
		spriteWidth,
		spriteHeight
	};
	Point2f peaShooterPos{ 0,0 };
	DrawTexture(g_PeaShooter.texture, peaShooterPos, srcRect);

}
void DrawSunflower()
{
	const int nrRows{ g_Sunflower.frames / g_Sunflower.cols };
	const float spriteWidth{ g_Sunflower.texture.width / g_Sunflower.cols };
	const float spriteHeight{ g_Sunflower.texture.height / nrRows };

	const Rectf srcRect
	{
		g_Sunflower.currentFrame * spriteWidth,
		spriteHeight,
		spriteWidth,
		spriteHeight
	};
	Point2f sunflowerPos{ 0,100 };
	DrawTexture(g_Sunflower.texture, sunflowerPos, srcRect);
}
void DrawWallnut()
{
	const int nrRows{ g_Wallnut.frames / g_Wallnut.cols };
	const float spriteWidth{ g_Wallnut.texture.width / g_Wallnut.cols };
	const float spriteHeight{ g_Wallnut.texture.height / nrRows };

	const Rectf srcRect
	{
		g_Wallnut.currentFrame * spriteWidth,
		spriteHeight,
		spriteWidth,
		spriteHeight
	};
	Point2f wallnutPos{ 0,200 };
	DrawTexture(g_Wallnut.texture, wallnutPos, srcRect);
}

void UpdatePeaShooter(float elapsedSec)
{
	g_PeaShooter.accumulatedTime += elapsedSec;
	if (g_PeaShooter.accumulatedTime > g_PeaShooter.frameTime)
	{
		if (g_PeaShooter.currentFrame <= g_PeaShooter.frames)
		{
			++g_PeaShooter.currentFrame;
			g_PeaShooter.accumulatedTime -= g_PeaShooter.frameTime;
		}
		else
		{
			g_PeaShooter.currentFrame = 0;
		}
	}

}
void UpdateSunflower(float elapsedSec)
{
	g_Sunflower.accumulatedTime += elapsedSec;
	if (g_Sunflower.accumulatedTime > g_Sunflower.frameTime)
	{
		if (g_Sunflower.currentFrame <= g_Sunflower.frames)
		{
			++g_Sunflower.currentFrame;
			g_Sunflower.accumulatedTime -= g_Sunflower.frameTime;
		}
		else
		{
			g_Sunflower.currentFrame = 0;
		}
	}
}
void UpdateWallnut(float elapsedSec)
{
	g_Wallnut.accumulatedTime += elapsedSec;
	if (g_Wallnut.accumulatedTime > g_Wallnut.frameTime)
	{
		if (g_Wallnut.currentFrame <= g_Wallnut.frames)
		{
			++g_Wallnut.currentFrame;
			g_Wallnut.accumulatedTime -= g_Wallnut.frameTime;
		}
		else
		{
			g_Wallnut.currentFrame = 0;
		}
	}
}
#pragma endregion