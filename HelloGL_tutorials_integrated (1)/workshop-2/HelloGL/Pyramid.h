#pragma once

#include "SceneObject.h"

class Pyramid : public SceneObject
{
public:
    Pyramid(Mesh* mesh, Texture2D* texture, float x, float y, float z);
    virtual ~Pyramid();

    virtual void Draw();
    virtual void Update();
};
