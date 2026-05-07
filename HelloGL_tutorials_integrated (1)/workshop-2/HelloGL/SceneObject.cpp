#include "SceneObject.h"

SceneObject::SceneObject(Mesh* mesh, Texture2D* texture, float x, float y, float z)
{
    _mesh = mesh;
    _texture = texture;
    _position = { x, y, z };
    _rotation = 0.0f;
    _rotationSpeed = 0.5f;

    _material.Ambient = { 0.8f, 0.05f, 0.05f, 1.0f };
    _material.Diffuse = { 0.8f, 0.05f, 0.05f, 1.0f };
    _material.Specular = { 1.0f, 1.0f, 1.0f, 1.0f };
    _material.Shininess = 80.0f;
}

SceneObject::~SceneObject()
{
}
