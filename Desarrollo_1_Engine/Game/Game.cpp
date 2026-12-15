#include "Game.h"

Game::Game()
{
	downAnim = nullptr;
	idleDownAnim = nullptr;
	leftAnim = nullptr;
	idleLeftAnim = nullptr;
	idleRightAnim = nullptr;
	rightAnim = nullptr;
	upAnim = nullptr;
	idleUpAnim = nullptr;
	map = nullptr;

	/*shape = Shape(ShapeType::Triangle);
	squareAuto = Shape(ShapeType::Square);*/

}

void Game::Play()
{
	EngineInit(800, 600, "Padoru Season");
	UpdateEngine();
}

enum State
{
	Sleft, Sright, Sup, Sdown
};

State linkState = Sdown;

void Game::Start()
{
	/*shape.SetPosition(1.0f, 0.0f, 0.0f);
	squareAuto.SetPosition(1.0f, 0.0f, 0.0f);*/

	padoru = Sprite("Res/Sprites/padoru.png");
	test = Sprite("Res/Sprites/R.png");
	link = Sprite("Res/Sprites/link.png");

	test.SetPosition(-0.5f, 0.0f, -1.0f);
	test.Scale(1.0f, 1.0f, 1.0f);

	padoru.SetPosition(-0.5f, 0.0f, -1.0f);
	padoru.Scale(1.0f, 1.0f, 1.0f);

	padoru.canCollision = true;
	link.canCollision = true;

	padoru.weight = 2;
	link.strength = 1;

	rightAnim = new Animation();
	rightAnim->AddFrame(0, 0, 96, 104, 961, 831, 0.001, 10);
	upAnim = new Animation();
	upAnim->AddFrame(0, 103, 96, 104, 961, 831, 0.001, 10);
	leftAnim = new Animation();
	leftAnim->AddFrame(2, 208, 96, 102, 961, 831, 0.001, 10);
	downAnim = new Animation();
	downAnim->AddFrame(2, 312, 96, 102, 961, 831, 0.001, 10);
	idleRightAnim = new Animation();
	idleRightAnim->AddFrame(2, 415, 96, 102, 961, 831, 0.007, 3);
	idleUpAnim = new Animation();
	idleUpAnim->AddFrame(2, 517, 96, 102, 961, 831, 0.007, 1);
	idleLeftAnim = new Animation();
	idleLeftAnim->AddFrame(2, 620, 96, 102, 961, 831, 0.007, 3);
	idleDownAnim = new Animation();
	idleDownAnim->AddFrame(2, 723, 96, 102, 961, 831, 0.007, 3);

	link.SetAnimation(idleDownAnim);
	link.SetPosition(0.5f, 0.0f, -1.0f);   //arranca sobre la madera, que es caminable
	//link.Scale(1.0f, 1.0f, 1.0f);

	//tilemap con recorte automatico
	///map = new TileMap("Res/Sprites/atlas.png", 32, 32);
	//map->SliceAtlas();
	/*int level[] = {
		 0,  1,  1,  1,  1,  1,  1,  2,
		 8,  9,  9,  9,  9,  9,  9, 10,
		 8,  9,  9, 13, -1,  9,  9, 10,
		 8,  9,  9,  9,  9,  9,  9, 10,
		16, 17, 17, 17, 17, 17, 17, 18
	};*/
	//map->SetMap(level, 8, 5, 1.0f, -4.0f, 2.5f);

	//tilemap seleccionando cada partes especificas del png
	map = new TileMap("Res/Sprites/atlas_pueblo.png", 32, 32);
	map->AddTile(0, 0, 204, 204, 2048, 2048);       //0 madera
	map->AddTile(810, 10, 180, 180, 2048, 2048);    //1 pasto
	map->AddTile(1650, 10, 200, 200, 2048, 2048);   //2 piedra
	map->AddTile(1440, 0, 195, 195, 2048, 2048);    //3 camino
	map->AddTile(1040, 620, 180, 180, 2048, 2048);  //4 ladrillo

	int level[] = {
		2, 2, 2, 2, 2, 2, 2, 2,
		2, 1, 1, 3, 3, 1, 1, 2,
		2, 1, 0, 0, 0, 0, 1, 2,
		2, 1, 1, 3, 3, 1, 1, 2,
		2, 4, 4, 4, 4, 4, 4, 2 };
	map->SetMap(level, 8, 5, 1.0f, -4.0f, 2.5f);

	//tiles que no se pueden pisar
	map->SetWalkable(2, false);   //piedra
	map->SetWalkable(4, false);   //ladrillo

}

float rotation = 0.0f;
float cameraX = 0.1f;
float cameraY = 0.1f;
float cameraZ = 8.0f;

const float valueModif = 0.01f;

float testX = -0.5f;

void Game::Update()
{
	//rotation += 0.001;
	////shape.Rotate(0, 0, a);
	///*shape.Scale(0.1 + a, 1, 1);
	//shape.SetPosition(-1 + a, 0, 0);
	//squareAuto.Draw();*/

	CameraMove(cameraX, cameraY, cameraZ);

	//squareAuto.Rotate(0.0f, 0.0f, 0.0f + a);

	//squareAuto.Draw();
	//shape.Draw();

	Input(KEYCODE_Z, cameraX, -valueModif);
	Input(KEYCODE_X, cameraY, -valueModif);
	Input(KEYCODE_C, cameraZ, -valueModif);

	Input(KEYCODE_V, cameraX, valueModif);
	Input(KEYCODE_B, cameraY, valueModif);
	Input(KEYCODE_N, cameraZ, valueModif);

	Input(KEYCODE_1, testX, valueModif);

	link.Rotate(0, 0, rotation);

	//guardamos donde estaba el player(en este caso link) antes de moverse
	float prevX = link.GetPositionX();
	float prevY = link.GetPositionY();

	if (GetKey(KEYCODE_A))
	{
		linkState = Sleft;
		link.SetAnimation(leftAnim);
		link.SetPosition(link.GetPositionX() - 0.001f, link.GetPositionY(), link.GetPositionZ());
	}
	else if (linkState == Sleft)
	{
		link.SetAnimation(idleLeftAnim);
	}

	if (GetKey(KEYCODE_D))
	{
		linkState = Sright;
		link.SetAnimation(rightAnim);
		link.SetPosition(link.GetPositionX() + 0.001f, link.GetPositionY(), link.GetPositionZ());
	}
	else if (linkState == Sright)
	{
		link.SetAnimation(idleRightAnim);
	}

	if (GetKey(KEYCODE_W))
	{
		linkState = Sup;
		link.SetAnimation(upAnim);
		link.SetPosition(link.GetPositionX(), link.GetPositionY() + 0.001f, link.GetPositionZ());
	}
	else if (linkState == Sup)
	{
		link.SetAnimation(idleUpAnim);
	}

	if (GetKey(KEYCODE_S))
	{
		linkState = Sdown;
		link.SetAnimation(downAnim);
		link.SetPosition(link.GetPositionX(), link.GetPositionY() - 0.001f, link.GetPositionZ());
	}
	else if (linkState == Sdown)
	{
		link.SetAnimation(idleDownAnim);
	}

	//si el player pisa un tile que no es caminable, vuelve a donde estaba
	if (map->CheckCollision(link.GetPositionX(), link.GetPositionY(), 0.8f, 0.8f))
		link.SetPosition(prevX, prevY, link.GetPositionZ());

	test.SetPosition(testX, 0.0f, -1.0f);

	//link.Rotate(0, 0, a);

	map->Draw();

	test.Draw();
	padoru.Draw();

	link.CheckCollisionAABB(padoru);
	link.Update();
	link.Draw();

}

bool Game::Input(int keycode, float& variable, float modif)
{
	if (GetKey(keycode))
	{
		variable += modif;
		return true;
	}
	return false;
}

void Game::Delete()
{
	if (rightAnim) delete rightAnim;
	if (leftAnim) delete leftAnim;
	if (upAnim) delete upAnim;
	if (downAnim) delete downAnim;
	if (idleRightAnim) delete idleRightAnim;
	if (idleUpAnim) delete idleUpAnim;
	if (idleLeftAnim) delete idleLeftAnim;
	if (idleDownAnim) delete idleDownAnim;
	if (map) delete map;
}