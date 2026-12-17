#include "Game.h"

const char* atlas = "Res/Sprites/battlecity.png";
const float playerSpeed = 1.5f;


const int mapW = 13;
const int mapH = 7;
const float tile = 0.5f;
const float mapX = -1.75f;
const float mapY = 1.75f;

const int FLOOR = 0;
const int SOLID = 1;

Game::Game()
{
	map = nullptr;
	upAnim = nullptr;
	downAnim = nullptr;
	leftAnim = nullptr;
	rightAnim = nullptr;
}
void Game::Play()
{
	EngineInit(800, 600, "Battle City");
	UpdateEngine();
}

void Game::Start()
{

	map = new TileMap(atlas, 16, 16);
	map->AddTile(336, 0, 16, 16, 400, 256);
	map->AddTile(256, 16, 16, 16, 400, 256);

	int level[] = {
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
	map->SetMap(level, mapW, mapH, tile, mapX, mapY);

	map->SetWalkable(SOLID, false);
	player = Sprite(atlas);

	upAnim = new Animation();
	upAnim->AddFrame(0, 240, 16, 16, 400, 256, 0.0002f, 2);
	leftAnim = new Animation();
	leftAnim->AddFrame(32, 240, 16, 16, 400, 256, 0.0002f, 2);
	downAnim = new Animation();
	downAnim->AddFrame(64, 240, 16, 16, 400, 256, 0.0002f, 2);
	rightAnim = new Animation();
	rightAnim->AddFrame(96, 240, 16, 16, 400, 256, 0.0002f, 2);

	player.SetAnimation(rightAnim);
	player.Scale(tile, tile, 1.0f);
	player.SetPosition(-1.0f, 0.0f, 0.0f);
}

void Game::Update()
{
	CameraMove(0.0f, 0.0f, 9.0f);

	float prevX = player.GetPositionX();
	float prevY = player.GetPositionY();
	float move = playerSpeed * Timer::GetDeltaTime();


	if (GetKey(KEYCODE_W))
	{
		player.SetAnimation(upAnim);
		player.SetPosition(prevX, prevY + move, 0.0f);
	}
	else if (GetKey(KEYCODE_S))
	{
		player.SetAnimation(downAnim);
		player.SetPosition(prevX, prevY - move, 0.0f);
	}
	else if (GetKey(KEYCODE_A))
	{
		player.SetAnimation(leftAnim);
		player.SetPosition(prevX - move, prevY, 0.0f);
	}
	else if (GetKey(KEYCODE_D))
	{
		player.SetAnimation(rightAnim);
		player.SetPosition(prevX + move, prevY, 0.0f);
	}

	if (map->CheckCollision(player.GetPositionX(), player.GetPositionY(), 0.4f, 0.4f))
	{
		player.SetPosition(prevX, prevY, 0.0f);
	}

	player.Update();


	map->Draw();
	player.Draw();
}

void Game::Delete()
{
	if (upAnim)
	{
		delete upAnim;
	}
	if (downAnim)
	{
		delete downAnim;
	}
	if (leftAnim)
	{
		delete leftAnim;
	}
	if (rightAnim)
	{
		delete rightAnim;
	}
	if (map)
	{
		delete map;
	}
}