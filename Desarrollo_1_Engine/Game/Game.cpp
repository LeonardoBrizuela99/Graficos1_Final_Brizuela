#include "Game.h"
#include <iostream>

const char* atlas = "Res/Sprites/battlecity.png";
const float playerSpeed = 1.5f;
const float attackSpeed = 5.0f;

const int mapW = 13;
const int mapH = 13;
const float tile = 0.5f;
const float mapX = -3.25f;
const float mapY = 3.25f;

const int FLOOR = 0;
const int SOLID = 1;
const int DESTROYABLE = 2;
const int WATER = 3;
const int BASE = 4;
const int FLAG = 5;

Game::Game()
{
	map = nullptr;
	upAnim = nullptr;
	downAnim = nullptr;
	leftAnim = nullptr;
	rightAnim = nullptr;
	attackUpAnim = nullptr;
	attackDownAnim = nullptr;
	attackLeftAnim = nullptr;
	attackRightAnim = nullptr;
	dirX = 0;
	dirY = 1;
	playerAlive = true;
	attackActive = false;
	attackDirX = 0;
	attackDirY = 0;
	actionWasDown = false;
	targetAnim = nullptr;
	targetAlive = true;
	explosionAnim = nullptr;
	explosionTime = 0;
	finished = false;
	won = false;
}

void Game::Play()
{
	EngineInit(800, 600, "Battle City");
	UpdateEngine();
}

void Game::Start()
{
	CameraMove(0.0f, 0.0f, 9.0f);

	map = new TileMap(atlas, 16, 16);
	map->AddTile(336, 0, 16, 16, 400, 256);
	map->AddTile(256, 16, 16, 16, 400, 256);
	map->AddTile(256, 0, 16, 16, 400, 256);
	map->AddTile(256, 32, 16, 16, 400, 256);
	map->AddTile(304, 32, 16, 16, 400, 256);
	map->AddTile(320, 32, 16, 16, 400, 256);

	int level[] = {
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0,
		0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0, 2, 0,
		0, 2, 0, 2, 0, 2, 1, 2, 0, 2, 0, 2, 0,
		0, 2, 0, 2, 0, 0, 0, 0, 0, 2, 0, 2, 0,
		0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0,
		1, 0, 2, 2, 0, 0, 0, 0, 0, 2, 2, 0, 1,
		0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0,
		0, 2, 0, 2, 0, 2, 2, 2, 0, 2, 0, 2, 0,
		0, 2, 0, 2, 0, 0, 0, 0, 0, 2, 0, 2, 0,
		0, 2, 0, 2, 3, 3, 0, 3, 3, 2, 0, 2, 0,
		0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 2, 4, 2, 0, 0, 0, 0, 0 };
	map->SetMap(level, mapW, mapH, tile, mapX, mapY);

	map->SetWalkable(SOLID, false);
	map->SetWalkable(DESTROYABLE, false);
	map->SetWalkable(WATER, false);
	map->SetWalkable(BASE, false);
	map->SetWalkable(FLAG, false);

	player = Sprite(atlas);

	upAnim = new Animation();
	upAnim->AddFrame(0, 240, 16, 16, 400, 256, 0.0002f, 2);
	leftAnim = new Animation();
	leftAnim->AddFrame(32, 240, 16, 16, 400, 256, 0.0002f, 2);
	downAnim = new Animation();
	downAnim->AddFrame(64, 240, 16, 16, 400, 256, 0.0002f, 2);
	rightAnim = new Animation();
	rightAnim->AddFrame(96, 240, 16, 16, 400, 256, 0.0002f, 2);

	player.SetAnimation(upAnim);
	player.Scale(tile, tile, 1.0f);
	player.SetPosition(-1.0f, -3.0f, 0.0f);

	attack = Sprite(atlas);
	attackUpAnim = new Animation();
	attackUpAnim->AddFrame(323, 150, 3, 4, 400, 256, 0.001f, 1);
	attackLeftAnim = new Animation();
	attackLeftAnim->AddFrame(330, 151, 4, 3, 400, 256, 0.001f, 1);
	attackDownAnim = new Animation();
	attackDownAnim->AddFrame(339, 150, 3, 4, 400, 256, 0.001f, 1);
	attackRightAnim = new Animation();
	attackRightAnim->AddFrame(346, 151, 4, 3, 400, 256, 0.001f, 1);
	attack.SetAnimation(attackUpAnim);
	attack.Scale(0.1f, 0.13f, 1.0f);

	target = Sprite(atlas);
	targetAnim = new Animation();
	targetAnim->AddFrame(192, 240, 16, 16, 400, 256, 0.0002f, 2);
	target.SetAnimation(targetAnim);
	target.Scale(tile, tile, 1.0f);
	target.SetPosition(0.0f, 3.0f, 0.0f);

	explosion = Sprite(atlas);
	explosionAnim = new Animation();
	explosionAnim->AddFrame(256, 112, 16, 16, 400, 256, 0.0003f, 3);
	explosion.SetAnimation(explosionAnim);
	explosion.Scale(tile, tile, 1.0f);
}

int Game::GetColumn(float x)
{
	if (x < mapX)
	{
		return -1;
	}
	return (int)((x - mapX) / tile);
}

int Game::GetRow(float y)
{
	if (y > mapY)
	{
		return -1;
	}
	return (int)((mapY - y) / tile);
}

bool Game::IsBlocked(float x, float y)
{
	if (x - 0.2f < mapX || x + 0.2f > mapX + mapW * tile ||
		y + 0.2f > mapY || y - 0.2f < mapY - mapH * tile)
	{
		return true;
	}
	return map->CheckCollision(x, y, 0.4f, 0.4f);
}

void Game::Explode(float x, float y)
{
	explosion.SetPosition(x, y, 0.0f);
	explosionAnim->currentTime = 0;
	explosionTime = 0.3f;
}

void Game::Update()
{
	
	if (!finished)
	{
		float prevX = player.GetPositionX();
		float prevY = player.GetPositionY();
		float move = playerSpeed * Timer::GetDeltaTime();

		if (GetKey(KEYCODE_W))
		{
			dirX = 0;
			dirY = 1;
			player.SetAnimation(upAnim);
			player.SetPosition(prevX, prevY + move, 0.0f);
		}
		else if (GetKey(KEYCODE_S))
		{
			dirX = 0;
			dirY = -1;
			player.SetAnimation(downAnim);
			player.SetPosition(prevX, prevY - move, 0.0f);
		}
		else if (GetKey(KEYCODE_A))
		{
			dirX = -1;
			dirY = 0;
			player.SetAnimation(leftAnim);
			player.SetPosition(prevX - move, prevY, 0.0f);
		}
		else if (GetKey(KEYCODE_D))
		{
			dirX = 1;
			dirY = 0;
			player.SetAnimation(rightAnim);
			player.SetPosition(prevX + move, prevY, 0.0f);
		}

		if (IsBlocked(player.GetPositionX(), player.GetPositionY()))
		{
			player.SetPosition(prevX, prevY, 0.0f);
		}

		float px = player.GetPositionX();
		float py = player.GetPositionY();
		float tx = target.GetPositionX();
		float ty = target.GetPositionY();

		if (targetAlive &&
			px > tx - 0.4f && px < tx + 0.4f &&
			py > ty - 0.4f && py < ty + 0.4f)
		{
			playerAlive = false;
			finished = true;
			won = false;
			Explode(px, py);
			
		}

		bool actionDown = GetKey(32);
		if (actionDown && !actionWasDown && !attackActive && playerAlive)
		{
			attackActive = true;
			attackDirX = dirX;
			attackDirY = dirY;
			attack.SetPosition(player.GetPositionX(), player.GetPositionY(), 0.0f);

			if (dirY > 0)
			{
				attack.SetAnimation(attackUpAnim);
				attack.Scale(0.1f, 0.13f, 1.0f);
			}
			else if (dirY < 0)
			{
				attack.SetAnimation(attackDownAnim);
				attack.Scale(0.1f, 0.13f, 1.0f);
			}
			else if (dirX < 0)
			{
				attack.SetAnimation(attackLeftAnim);
				attack.Scale(0.13f, 0.1f, 1.0f);
			}
			else
			{
				attack.SetAnimation(attackRightAnim);
				attack.Scale(0.13f, 0.1f, 1.0f);
			}
		}
		actionWasDown = actionDown;

		if (attackActive)
		{
			float ax = attack.GetPositionX() + attackDirX * attackSpeed * Timer::GetDeltaTime();
			float ay = attack.GetPositionY() + attackDirY * attackSpeed * Timer::GetDeltaTime();
			attack.SetPosition(ax, ay, 0.0f);

			int column = GetColumn(ax);
			int row = GetRow(ay);
			Tile* t = map->GetTile(column, row);

			if (t == nullptr)
			{
				attackActive = false;
			}
			else if (t->id == DESTROYABLE)
			{
				map->SetTile(column, row, FLOOR);
				attackActive = false;
				Explode(ax, ay);
			}
			else if (t->id == SOLID)
			{
				attackActive = false;
				Explode(ax, ay);
			}
			else if (t->id == BASE)
			{
				map->SetTile(column, row, FLAG);
				attackActive = false;
				finished = true;
				won = false;
				Explode(ax, ay);
			
			}

			if (attackActive && targetAlive &&
				ax > tx - tile / 2 && ax < tx + tile / 2 &&
				ay > ty - tile / 2 && ay < ty + tile / 2)
			{
				targetAlive = false;
				attackActive = false;
				finished = true;
				won = true;
				Explode(tx, ty);

			}
		}

		if (targetAlive)
		{
			target.Update();
		}

		player.Update();
	}

	if (explosionTime > 0)
	{
		explosion.Update();
		explosionTime -= Timer::GetDeltaTime();
	}

	map->Draw();

	if (targetAlive)
	{
		target.Draw();
	}

	if (attackActive)
	{
		attack.Draw();
	}

	if (playerAlive)
	{
		player.Draw();
	}

	if (explosionTime > 0)
	{
		explosion.Draw(); 
	}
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
	if (attackUpAnim)
	{
		delete attackUpAnim;
	}
	if (attackDownAnim)
	{
		delete attackDownAnim;
	}
	if (attackLeftAnim)
	{
		delete attackLeftAnim;
	}
	if (attackRightAnim)
	{
		delete attackRightAnim;
	}
	if (targetAnim)
	{
		delete targetAnim;
	}
	if (explosionAnim)
	{
		delete explosionAnim;
	}
	if (map)
	{
		delete map;
	}
}