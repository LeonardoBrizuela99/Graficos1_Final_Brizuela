#ifndef TILE_H
#define TILE_H
#include "export.h"
#include "Entity2D.h"
#include "Frame.h"

class ENGINE_API Tile : public Entity2D
{
public:
    Tile();
    Tile(unsigned int textureId, bool hasAlpha);
    ~Tile();
    void SetTexture(unsigned int textureId, bool hasAlpha);
    void SetTextureCoordinate(float u0, float v0, float u1, float v1,
        float u2, float v2, float u3, float v3);
    void SetFrame(const Frame& frame);
    void Draw();
    void SetWalkable(bool value);
    bool IsWalkable();
    int id;
    bool walkable;

private:
    static const int vertexLength = 36;
    float vertexTile[vertexLength] = {
         0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f,   1.0f, 1.0f,
         0.5f, -0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f,   1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f,   0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 1.0f,  1.0f,   0.0f, 1.0f
    };
    static const int indexLength = 6;
    unsigned int index[indexLength] = {
        0, 1, 3,
        1, 2, 3
    };
    unsigned int texture;
    bool alpha;
};
#endif