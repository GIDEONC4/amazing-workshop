#include "Pyramid.h"

#include <Windows.h>
#include <gl/GL.h>
#include "GL/freeglut.h"

Pyramid::Pyramid(Mesh* mesh, Texture2D* texture, float x, float y, float z)
    : SceneObject(mesh, texture, x, y, z)
{
    _material.Ambient = { 0.05f, 0.25f, 0.8f, 1.0f };
    _material.Diffuse = { 0.05f, 0.25f, 0.8f, 1.0f };
    _material.Specular = { 1.0f, 1.0f, 1.0f, 1.0f };
    _material.Shininess = 40.0f;
}

Pyramid::~Pyramid()
{
}

void Pyramid::Draw()
{
    if (_mesh == nullptr || _mesh->Vertices == nullptr || _mesh->Indices == nullptr)
    {
        return;
    }

    glMaterialfv(GL_FRONT, GL_AMBIENT, &_material.Ambient.x);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, &_material.Diffuse.x);
    glMaterialfv(GL_FRONT, GL_SPECULAR, &_material.Specular.x);
    glMaterialf(GL_FRONT, GL_SHININESS, _material.Shininess);

    glPushMatrix();
    glTranslatef(_position.x, _position.y, _position.z);

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, _mesh->Vertices);

    glDrawElements(GL_TRIANGLES, _mesh->IndexCount, GL_UNSIGNED_SHORT, _mesh->Indices);

    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
}

void Pyramid::Update()
{
    // Static object - no movement needed.
}
