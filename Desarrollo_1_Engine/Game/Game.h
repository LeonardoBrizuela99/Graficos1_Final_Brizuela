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
	bool playerAlive;

	Sprite attack;
	Animation* attackUpAnim;
	Animation* attackDownAnim;
	Animation* attackLeftAnim;
	Animation* attackRightAnim;
	bool attackActive;
	float attackDirX;
	float attackDirY;
	bool actionWasDown;

	Sprite target;
	Animation* targetAnim;
	bool targetAlive;

	Sprite explosion;
	Animation* explosionAnim;
	float explosionTime;

	bool finished;
	bool won;

	void Start();
	void Update();
	void Delete();

	int GetColumn(float x);
	int GetRow(float y);
	bool IsBlocked(float x, float y);
	void Explode(float x, float y);

public:
	Game();
	void Play();
};