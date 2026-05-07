#include "HelloGL.h"
#include "MeshLoader.h"
#include "Cube.h"
#include "BinaryTreeExample.h"

#include <iostream>

HelloGL::HelloGL(int argc, char* argv[])
{
    GLUTCallbacks::Init(this);

    _cubeMesh = nullptr;
    _cubeTexture = nullptr;
    _sceneObjects = nullptr;

    InitGL(argc, argv);
    InitObjects();
    InitLighting();

    // Binary tree tutorial test output. This proves the binary tree code runs.
    TreeNode* tree = BinaryTreeExample::MakeTree();
    std::cout << "Pre-order: ";
    BinaryTreeExample::PreOrder(tree);
    std::cout << std::endl;
    std::cout << "In-order: ";
    BinaryTreeExample::InOrder(tree);
    std::cout << std::endl;
    std::cout << "Post-order: ";
    BinaryTreeExample::PostOrder(tree);
    std::cout << std::endl;
    BinaryTreeExample::DeleteTree(tree);

    glutMainLoop();
}

HelloGL::~HelloGL()
{
    delete _sceneObjects;
    delete _cubeTexture;
    MeshLoader::Free(_cubeMesh);
}

void HelloGL::InitGL(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(200, 200);
    glutCreateWindow("HelloGL Tutorial Project");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, 1.0f, 1.0f, 100.0f);

    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(GLUTCallbacks::Display);
    glutKeyboardFunc(GLUTCallbacks::Keyboard);
    glutTimerFunc(16, GLUTCallbacks::Timer, 16);
}

void HelloGL::InitObjects()
{
    _camera.eye = { 0.0f, 0.0f, 8.0f };
    _camera.center = { 0.0f, 0.0f, 0.0f };
    _camera.up = { 0.0f, 1.0f, 0.0f };

    _cubeMesh = MeshLoader::Load((char*)"cube.txt");

    _cubeTexture = new Texture2D();
    _cubeTexture->CreateCheckerTexture();

    _sceneObjects = new LinkedList();

    _sceneObjects->InsertFirst(new Cube(_cubeMesh, _cubeTexture, -1.6f, 0.0f, 0.0f));
    _sceneObjects->InsertFirst(new Cube(_cubeMesh, _cubeTexture, 1.6f, 0.0f, 0.0f));
}

void HelloGL::InitLighting()
{
    _light.Ambient = { 0.2f, 0.2f, 0.2f, 1.0f };
    _light.Diffuse = { 0.7f, 0.7f, 0.7f, 1.0f };
    _light.Specular = { 0.8f, 0.8f, 0.8f, 1.0f };
    _lightPosition = { 1.0f, 1.0f, 1.0f, 0.0f };
}

void HelloGL::Display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(_camera.eye.x, _camera.eye.y, _camera.eye.z,
              _camera.center.x, _camera.center.y, _camera.center.z,
              _camera.up.x, _camera.up.y, _camera.up.z);

    glLightfv(GL_LIGHT0, GL_AMBIENT, &_light.Ambient.x);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &_light.Diffuse.x);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &_light.Specular.x);
    glLightfv(GL_LIGHT0, GL_POSITION, &_lightPosition.x);

    if (_sceneObjects != nullptr)
    {
        _sceneObjects->DrawAll();
    }

    Vector3 textPosition = { -3.7f, 3.2f, -5.0f };
    Color textColor = { 1.0f, 1.0f, 1.0f };
    DrawString("HelloGL: File IO + Mesh + Texture + Lighting + Linked List", &textPosition, &textColor);

    glFlush();
    glutSwapBuffers();
}

void HelloGL::Update()
{
    if (_sceneObjects != nullptr)
    {
        _sceneObjects->UpdateAll();
    }

    glutPostRedisplay();
}

void HelloGL::Keyboard(unsigned char key, int x, int y)
{
    if (key == 'w') _camera.eye.z -= 0.3f;
    if (key == 's') _camera.eye.z += 0.3f;
    if (key == 'a') _camera.eye.x -= 0.3f;
    if (key == 'd') _camera.eye.x += 0.3f;
}

void HelloGL::DrawString(const char* text, Vector3* position, Color* color)
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glColor3f(color->r, color->g, color->b);
    glRasterPos3f(position->x, position->y, position->z);
    glutBitmapString(GLUT_BITMAP_HELVETICA_18, reinterpret_cast<const unsigned char*>(text));
    glPopMatrix();

    glEnable(GL_LIGHTING);
}
