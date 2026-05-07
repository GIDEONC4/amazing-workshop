#include "Cube.h"

#include <Windows.h>
#include <gl/GL.h>
#include "GL/freeglut.h"

Cube::Cube(Mesh* mesh, Texture2D* texture, float x, float y, float z)
    : SceneObject(mesh, texture, x, y, z)
{
    _rotationSpeed = 0.7f;
}

Cube::~Cube()
{
}

void Cube::SetMaterial()
{
    glMaterialfv(GL_FRONT, GL_AMBIENT, &_material.Ambient.x);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, &_material.Diffuse.x);
    glMaterialfv(GL_FRONT, GL_SPECULAR, &_material.Specular.x);
    glMaterialf(GL_FRONT, GL_SHININESS, _material.Shininess);
}

void Cube::Draw()
{
    if (_mesh == nullptr || _mesh->Vertices == nullptr || _mesh->Indices == nullptr)
    {
        return;
    }

    SetMaterial();

    if (_texture != nullptr && _texture->GetID() > 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, _texture->GetID());
    }

    glPushMatrix();
    glTranslatef(_position.x, _position.y, _position.z);
    glRotatef(_rotation, 1.0f, 1.0f, 0.0f);

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, _mesh->Vertices);

    if (_mesh->TexCoords != nullptr)
    {
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glTexCoordPointer(2, GL_FLOAT, 0, _mesh->TexCoords);
    }

    if (_mesh->Normals != nullptr)
    {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, _mesh->Normals);
    }

    glDrawElements(GL_TRIANGLES, _mesh->IndexCount, GL_UNSIGNED_SHORT, _mesh->Indices);

    if (_mesh->Normals != nullptr)
    {
        glDisableClientState(GL_NORMAL_ARRAY);
    }

    if (_mesh->TexCoords != nullptr)
    {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }

    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}

void Cube::Update()
{
    _rotation += _rotationSpeed;

    if (_rotation >= 360.0f)
    {
        _rotation = 0.0f;
    }
}
