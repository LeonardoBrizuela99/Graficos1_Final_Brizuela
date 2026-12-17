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

	void Start();
	void Update();
	void Delete();

public:
	Game();
	void Play();
};