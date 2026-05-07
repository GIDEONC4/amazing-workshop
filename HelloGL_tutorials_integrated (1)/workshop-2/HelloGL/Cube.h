#pragma once

#include "SceneObject.h"

class Cube : public SceneObject
{
public:
    Cube(Mesh* mesh, Texture2D* texture, float x, float y, float z);
    virtual ~Cube();

    virtual void Draw();
    virtual void Update();

private:
    void SetMaterial();
};
