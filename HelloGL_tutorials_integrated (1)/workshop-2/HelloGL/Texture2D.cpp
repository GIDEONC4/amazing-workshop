#include "Texture2D.h"

#include <fstream>
#include <iostream>

using namespace std;

Texture2D::Texture2D()
{
    _ID = 0;
    _width = 0;
    _height = 0;
}

Texture2D::~Texture2D()
{
    if (_ID != 0)
    {
        glDeleteTextures(1, &_ID);
    }
}

bool Texture2D::Load(char* path, int width, int height)
{
    ifstream inFile(path, ios::binary);

    if (!inFile.good())
    {
        cerr << "Could not open texture file: " << path << endl;
        CreateCheckerTexture();
        return false;
    }

    _width = width;
    _height = height;

    inFile.seekg(0, ios::end);
    int fileSize = static_cast<int>(inFile.tellg());
    char* textureData = new char[fileSize];

    inFile.seekg(0, ios::beg);
    inFile.read(textureData, fileSize);
    inFile.close();

    glGenTextures(1, &_ID);
    glBindTexture(GL_TEXTURE_2D, _ID);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);

    delete[] textureData;
    cout << path << " texture loaded." << endl;
    return true;
}

void Texture2D::CreateCheckerTexture()
{
    _width = 2;
    _height = 2;

    unsigned char textureData[] =
    {
        255, 255, 255,   80, 80, 80,
        80, 80, 80,      255, 255, 255
    };

    glGenTextures(1, &_ID);
    glBindTexture(GL_TEXTURE_2D, _ID);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, _width, _height, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);
}
