#pragma once

#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "GL/freeglut.h"
#include "GLUTCallbacks.h"
#include "Structures.h"
#include "LinkedList.h"
#include "Texture2D.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "freeglut.lib")

class HelloGL
{
public:
    HelloGL(int argc, char* argv[]);
    ~HelloGL();

    void Display();
    void Update();
    void Keyboard(unsigned char key, int x, int y);
    void DrawString(const char* text, Vector3* position, Color* color);

    void InitGL(int argc, char* argv[]);
    void InitObjects();
    void InitLighting();

private:
    Camera _camera;
    Lighting _light;
    Vector4 _lightPosition;

    Mesh* _cubeMesh;
    Texture2D* _cubeTexture;
    LinkedList* _sceneObjects;
};
