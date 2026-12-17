#include "GraphicsEngine/BaseGame.h"
#include "GraphicsEngine/Animation.h"
#include "GraphicsEngine/TileMap.h"

class Game : public BaseGame
{
private:
	TileMap* map;

	Sprite player;
	Animation* upAnim;
	Animation* downAnim;
	Animation* leftAnim;
	Animation* rightAnim;
	float dirX;
	float dirY;

	Sprite attack;
	Animation* attackAnim;
	bool attackActive;
	float attackDirX;
	float attackDirY;
	bool actionWasDown;

	Sprite target;
	Animation* targetAnim;
	bool targetAlive;

	void Start();
	void Update();
	void Delete();

	int GetColumn(float x);
	int GetRow(float y);

public:
	Game();
	void Play();
};