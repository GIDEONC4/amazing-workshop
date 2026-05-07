#pragma once

#include "Structures.h"
#include "Texture2D.h"

class SceneObject
{
protected:
    Mesh* _mesh;
    Texture2D* _texture;
    Vector3 _position;
    GLfloat _rotation;
    GLfloat _rotationSpeed;
    Material _material;

public:
    SceneObject(Mesh* mesh, Texture2D* texture, float x, float y, float z);
    virtual ~SceneObject();

    virtual void Draw() = 0;
    virtual void Update() = 0;

    Vector3 GetPosition() const { return _position; }
};
