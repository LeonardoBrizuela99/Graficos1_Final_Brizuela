#ifndef TILEMAP_H
#define TILEMAP_H
#include "export.h"
#include "Frame.h"
#include "Tile.h"
#include <vector>

class ENGINE_API TileMap
{
public:
	TileMap(const char* atlasPath, int tileWidthPx, int tileHeightPx);
	~TileMap();

	int AddTile(float xTile, float yTile, float widthTile, float heightTile,
		float textureWidth, float textureHeight);
	void SliceAtlas();

	void SetMap(const int* ids, int columns, int rows, float tileSize, float originX, float originY);
	void SetTile(int column, int row, int tileId);
	Tile* GetTile(int column, int row);

	void SetWalkable(int tileId, bool walkable);
	bool CheckCollision(float x, float y, float width, float height);

	void Draw();

	std::vector<Frame> tileSet;
	std::vector<Tile> myTiles;
	std::vector<bool> walkableIds;

private:
	unsigned int texture;
	bool alpha;
	int atlasWidth;
	int atlasHeight;
	int tileWidth;
	int tileHeight;
	int mapColumns;
	int mapRows;
	float mapTileSize;
	float mapOriginX;
	float mapOriginY;
};
#endif