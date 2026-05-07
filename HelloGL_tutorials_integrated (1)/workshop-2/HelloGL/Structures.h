#pragma once

#include <Windows.h>
#include <gl/GL.h>

struct Vector3
{
    GLfloat x, y, z;
};

struct Vector4
{
    GLfloat x, y, z, w;
};

struct Color
{
    GLfloat r, g, b;
};

struct TexCoord
{
    GLfloat u, v;
};

struct Camera
{
    Vector3 eye;
    Vector3 center;
    Vector3 up;
};

struct Lighting
{
    Vector4 Ambient;
    Vector4 Diffuse;
    Vector4 Specular;
};

struct Material
{
    Vector4 Ambient;
    Vector4 Diffuse;
    Vector4 Specular;
    GLfloat Shininess;
};

struct Mesh
{
    Vector3* Vertices;
    TexCoord* TexCoords;
    Vector3* Normals;
    GLushort* Indices;

    int VertexCount;
    int TexCoordCount;
    int NormalCount;
    int IndexCount;

    Mesh()
    {
        Vertices = nullptr;
        TexCoords = nullptr;
        Normals = nullptr;
        Indices = nullptr;
        VertexCount = 0;
        TexCoordCount = 0;
        NormalCount = 0;
        IndexCount = 0;
    }
};
