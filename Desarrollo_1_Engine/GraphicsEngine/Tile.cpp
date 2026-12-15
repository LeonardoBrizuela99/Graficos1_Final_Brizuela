#include "Tile.h"
#include "TextureImporter.h"

Tile::Tile() : Entity2D()
{
	id = -1;
	walkable = true;
	texture = 0;
	alpha = false;
}

Tile::Tile(unsigned int textureId, bool hasAlpha) : Entity2D()
{
	id = -1;
	walkable = true;
	texture = textureId;
	alpha = hasAlpha;
}

Tile::~Tile()
{
}

void Tile::SetTexture(unsigned int textureId, bool hasAlpha)
{
	texture = textureId;
	alpha = hasAlpha;
}

void Tile::SetTextureCoordinate(float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3)
{
	vertexTile[7] = u3;
	vertexTile[8] = v3;

	vertexTile[16] = u1;
	vertexTile[17] = v1;

	vertexTile[25] = u0;
	vertexTile[26] = v0;

	vertexTile[34] = u2;
	vertexTile[35] = v2;
}

void Tile::SetFrame(const Frame& frame)
{
	SetTextureCoordinate(frame.coords[0].U, frame.coords[0].V,
		frame.coords[1].U, frame.coords[1].V,
		frame.coords[2].U, frame.coords[2].V,
		frame.coords[3].U, frame.coords[3].V);
}

void Tile::Draw()
{
	TextureImporter::BindTexture(texture);
	renderer->SpriteDraw(vertexTile, vertexLength, index, indexLength, model, alpha);
}

void Tile::SetWalkable(bool value)
{
	walkable = value;
}

bool Tile::IsWalkable()
{
	return walkable;
}