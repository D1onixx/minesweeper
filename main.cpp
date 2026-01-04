/*
g++ main.cpp -o main.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm
g++ main.cpp -o minesweeper.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -static-libgcc -static-libstdc++
g++ main.cpp -o minesweeper.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -static-libgcc -static-libstdc++ -mwindows
*/
#define RAYLIB_STATIC
#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <cmath>

#include "block.hpp"





static void InitGame(void);
static void UpdateGame(void);
static void DrawGame(void);

static void LoadAssets(void);
static void UnloadAssets(void);
static void RestartGame(void);

static void InitTile(block& Tile);



Camera2D camera;

const int mapSizeX = 30;
const int mapSizeY = 16;
const int Bombs = 99;
int bombs;

int ScreenWidth = mapSizeX*30;
int ScreenHeight = mapSizeY*30;


Texture2D texture_closed;
	Texture2D texture_opened;
	Texture2D texture_bomb_exploded;
	Texture2D texture_bomb_defused;
	Texture2D texture_marked;
	Texture2D texture_ready;

static Sound sound_open;
static Sound sound_win;
static Sound sound_exlode;

static bool loadedTiles;
static bool endgame;

static block map[mapSizeX][mapSizeY];

int main() {
	loadedTiles = false;

	InitWindow(ScreenWidth, ScreenHeight, "Minesweeper - Dionixx");
	


	InitAudioDevice();
	LoadAssets();
	InitGame();

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		UpdateGame();
    	DrawGame();
    }

	UnloadAssets();

	quick_exit(0);
	return 0;
}

int CheckForValue(int x, int y) {
	int value = 0;
	int circle[8][2] = {
			{0, 1}, {1, 0}, {1, 1}, {0, -1},
			{-1, 0}, {1, -1}, {-1, 1}, {-1, -1}
		};
	for (int i = 0; i < 8; i ++) {
		if (!(x + circle[i][0] < 0 || x + circle[i][0] > mapSizeX-1 || y + circle[i][1] < 0 || y + circle[i][1] > mapSizeY-1))
			if (map[x + circle[i][0]][y + circle[i][1]].value == -1) value ++;
	}
	return value;
}

void OpenAllClose(block& tile, int x, int y) {
	int value = 0;
	bool rounded = true;
	int circle[8][2] = {
			{0, 1}, {1, 0}, {1, 1}, {0, -1},
			{-1, 0}, {1, -1}, {-1, 1}, {-1, -1}
		};
	for (int i = 0; i < 8; i ++) {
		if (!(x + circle[i][0] < 0 || x + circle[i][0] > mapSizeX-1 || y + circle[i][1] < 0 || y + circle[i][1] > mapSizeY-1)) {
			if (map[x + circle[i][0]][y + circle[i][1]].marked)
			{
				value ++;
			}
			else if (!map[x + circle[i][0]][y + circle[i][1]].opened) rounded = false;
		}
	}
	if (value == tile.value) {
		for (int i = 0; i < 8; i ++) {
			if (!(x + circle[i][0] < 0 || x + circle[i][0] > mapSizeX-1 || y + circle[i][1] < 0 || y + circle[i][1] > mapSizeY-1)) {
				if (!map[x + circle[i][0]][y + circle[i][1]].marked && !map[x + circle[i][0]][y + circle[i][1]].opened) map[x + circle[i][0]][y + circle[i][1]].Open();
			}
		}
		if (!rounded) PlaySound(sound_open);
	}
}
void EndGame(bool win) {
	if(win)
	{
		PlaySound(sound_win);
	}
	else
	{
		for (int x = 0; x < mapSizeX; x ++)
			for (int y = 0; y < mapSizeY; y ++)
				map[x][y].Open();
		PlaySound(sound_exlode);
	}
	endgame = true;
}
void InitGame() {
	camera.target = {0, 0};
	camera.offset = {1, 1};
	camera.zoom = 1;
	camera.rotation = 0.0f;
	endgame = false;

	for (int x = 0; x < mapSizeX; x ++) {
		for (int y = 0; y < mapSizeY; y ++) {
			map[x][y].value = 0;
			map[x][y].properties.x = x*30;
			map[x][y].properties.y = y*30;
		}
	}
	bombs = Bombs;
	
	while (bombs > 0)
	{
		int x = GetRandomValue(0, mapSizeX-1);
		int y = GetRandomValue(0, mapSizeY-1);
		if (map[x][y].value != -1) 
		{
			map[x][y].value = -1;
			bombs --;
		}
	}
	for (int x = 0; x < mapSizeX; x ++) {
		for (int y = 0; y < mapSizeY; y ++) {
			if (!loadedTiles) InitTile(map[x][y]);
			if (map[x][y].value != -1) map[x][y].value = CheckForValue(x, y);
		}
	}
	bool found_hollow = false;
	while (!found_hollow)
	{
		int x = GetRandomValue(0, mapSizeX-1);
		int y = GetRandomValue(0, mapSizeY-1);
		if (map[x][y].value == 0) {
			found_hollow = true;
			map[x][y].ready = true;
		}
	}
	loadedTiles = true;

}

void UpdateGame() {
	if (endgame) {
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) RestartGame();
		return;
	}
	Vector2 MousePosition = GetScreenToWorld2D(GetMousePosition(), camera);
	for (int x = 0; x < mapSizeX; x ++) {
		for (int y = 0; y < mapSizeY; y ++) {
			if (CheckCollisionPointRec(MousePosition, map[x][y].properties) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !map[x][y].opened) {
				map[x][y].marked = !map[x][y].marked;
			}
			if (CheckCollisionPointRec(MousePosition, map[x][y].properties) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !map[x][y].opened && !map[x][y].marked) {
				map[x][y].Open();
				PlaySound(sound_open);
			}
			else if (CheckCollisionPointRec(MousePosition, map[x][y].properties) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && map[x][y].opened) {
				OpenAllClose(map[x][y], x, y);
			}
		}
	}
	for (int x = 0; x < mapSizeX; x ++)
		for (int y = 0; y < mapSizeY; y ++)
			if (map[x][y].opened && map[x][y].value == 0) {
				int circle[8][2] = { {0, 1}, {1, 0}, {1, 1}, {0, -1}, {-1, 0}, {1, -1}, {-1, 1}, {-1, -1} };
				for (int i = 0; i < 8; i ++) 
					if (!(x + circle[i][0] < 0 || x + circle[i][0] > mapSizeX-1 || y + circle[i][1] < 0 || y + circle[i][1] > mapSizeY-1))
					{
						if (!map[x + circle[i][0]][y + circle[i][1]].marked) map[x + circle[i][0]][y + circle[i][1]].Open();
					}
			}
	int opened = 0;
	for (int x = 0; x < mapSizeX; x ++)
	{
		for (int y = 0; y < mapSizeY; y ++)
		{
			if (map[x][y].value != -1 && map[x][y].opened) opened ++;
		}
	}
	if (opened == mapSizeX*mapSizeY - Bombs) EndGame(true);

	for (int x = 0; x < mapSizeX; x ++)
	{
		for (int y = 0; y < mapSizeY; y ++)
		{
			if (endgame) return;
			if (map[x][y].exploded) EndGame(false);
		}
	}
}

void DrawGame() {
	BeginDrawing();
	BeginMode2D(camera);
	ClearBackground(DARKGRAY);

	for (int x = 0; x < mapSizeX; x ++) {
		for (int y = 0; y < mapSizeY; y ++) {
			map[x][y].Draw();
		}
	}


	EndMode2D();
	EndDrawing();
}
void LoadAssets() {
	texture_closed = LoadTexture("assets/closed.png");
	texture_opened = LoadTexture("assets/opened.png");
	texture_bomb_exploded = LoadTexture("assets/bomb_exploded.png");
	texture_bomb_defused = LoadTexture("assets/bomb_defused.png");
	texture_marked = LoadTexture("assets/marked.png");
	texture_ready = LoadTexture("assets/ready.png");

	sound_exlode = LoadSound("assets/explode.mp3");
	sound_open = LoadSound("assets/open.mp3");
	sound_win = LoadSound("assets/win.wav");
}
void UnloadAssets() {
	UnloadTexture(texture_closed);
	UnloadTexture(texture_opened);
	UnloadTexture(texture_bomb_exploded);
	UnloadTexture(texture_bomb_defused);
	UnloadTexture(texture_marked);
	UnloadTexture(texture_ready);

	UnloadSound(sound_win);
	UnloadSound(sound_open);
	UnloadSound(sound_exlode);
}
void InitTile(block& Tile) {
	Tile.texture_ready = texture_ready;
	Tile.texture_closed = texture_closed;
	Tile.texture_marked = texture_marked;
	Tile.texture_opened = texture_opened;
	Tile.texture_bomb_exploded = texture_bomb_exploded;
	Tile.texture_bomb_defused = texture_bomb_defused;
}
void RestartGame()
{
	for (int x = 0; x < mapSizeX; x ++) {
		for (int y = 0; y < mapSizeY; y ++) {
			map[x][y].RestartTile();
		}
	}
	InitGame();
}