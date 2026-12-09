#include "TileMap.h"
#include "TextureImporter.h"
#include "GL/glew.h"
#include <iostream>
using namespace std;

TileMap::TileMap(const char* atlasPath, int tileWidthPx, int tileHeightPx)
{
	TextureData data = TextureImporter::ImportTexture(atlasPath);
	texture = data.texture;
	alpha = (data.nrChannels == 4);
	atlasWidth = data.width;
	atlasHeight = data.height;
	tileWidth = tileWidthPx;
	tileHeight = tileHeightPx;
	mapColumns = 0;
	mapRows = 0;
	mapTileSize = 1.0f;
	mapOriginX = 0.0f;
	mapOriginY = 0.0f;

	if (data.pixelData == nullptr)
	{
		atlasWidth = 0;
		atlasHeight = 0;
		cout << "No se pudo cargar el atlas: " << atlasPath << endl;
		return;
	}

	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	cout << "Atlas: " << atlasWidth << " x " << atlasHeight << " canales: " << data.nrChannels << endl;
}

TileMap::~TileMap()
{
	myTiles.clear();
	tileSet.clear();
}

int TileMap::AddTile(float xTile, float yTile, float widthTile, float heightTile, float textureWidth, float textureHeight)
{
	float vBottom = (textureHeight - (yTile + heightTile)) / textureHeight;
	float vTop = (textureHeight - yTile) / textureHeight;

	Frame frame;
	frame.coords[0].U = xTile / textureWidth;
	frame.coords[0].V = vBottom;

	frame.coords[1].U = (xTile + widthTile) / textureWidth;
	frame.coords[1].V = vBottom;

	frame.coords[2].U = xTile / textureWidth;
	frame.coords[2].V = vTop;

	frame.coords[3].U = (xTile + widthTile) / textureWidth;
	frame.coords[3].V = vTop;

	tileSet.push_back(frame);
	return static_cast<int>(tileSet.size()) - 1;
}

void TileMap::SliceAtlas()
{
	if (atlasWidth <= 0 || atlasHeight <= 0 || tileWidth <= 0 || tileHeight <= 0)
		return;

	int columns = atlasWidth / tileWidth;
	int rows = atlasHeight / tileHeight;

	for (int row = 0; row < rows; row++)
	{
		for (int column = 0; column < columns; column++)
		{
			AddTile(static_cast<float>(column * tileWidth), static_cast<float>(row * tileHeight),
				static_cast<float>(tileWidth), static_cast<float>(tileHeight),
				static_cast<float>(atlasWidth), static_cast<float>(atlasHeight));
		}
	}
	cout << "Tiles en el atlas: " << tileSet.size() << " (" << columns << " x " << rows << ")" << endl;
}

void TileMap::SetMap(const int* ids, int columns, int rows, float tileSize, float originX, float originY)
{
	mapColumns = columns;
	mapRows = rows;
	mapTileSize = tileSize;
	mapOriginX = originX;
	mapOriginY = originY;

	myTiles.clear();
	myTiles.reserve(columns * rows);

	for (int row = 0; row < rows; row++)
	{
		for (int column = 0; column < columns; column++)
		{
			Tile tile(texture, alpha);
			tile.SetPosition(originX + column * tileSize + tileSize * 0.5f,
				originY - row * tileSize - tileSize * 0.5f, 0.0f);
			tile.Scale(tileSize, tileSize, 1.0f);
			myTiles.push_back(tile);
			SetTile(column, row, ids[row * columns + column]);
		}
	}
}

void TileMap::SetTile(int column, int row, int tileId)
{
	Tile* tile = GetTile(column, row);
	if (!tile)
		return;

	if (tileId < 0 || tileId >= static_cast<int>(tileSet.size()))
	{
		tile->id = -1;
		return;
	}

	tile->id = tileId;
	tile->SetFrame(tileSet[tileId]);
}

Tile* TileMap::GetTile(int column, int row)
{
	if (column < 0 || row < 0 || column >= mapColumns || row >= mapRows)
		return nullptr;

	int position = row * mapColumns + column;
	if (position >= static_cast<int>(myTiles.size()))
		return nullptr;

	return &myTiles[position];
}

void TileMap::Draw()
{
	for (size_t i = 0; i < myTiles.size(); i++)
	{
		if (myTiles[i].id >= 0)
			myTiles[i].Draw();
	}
}