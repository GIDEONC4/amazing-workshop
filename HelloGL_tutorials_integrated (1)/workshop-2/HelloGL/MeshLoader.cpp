#include "MeshLoader.h"

#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static vector<float> ReadNumbersFromLine(const string& line)
{
    vector<float> values;
    regex numberPattern("[-+]?[0-9]*\\.?[0-9]+");

    auto begin = sregex_iterator(line.begin(), line.end(), numberPattern);
    auto end = sregex_iterator();

    for (auto it = begin; it != end; ++it)
    {
        values.push_back(static_cast<float>(atof(it->str().c_str())));
    }

    return values;
}

static string ReadUsefulLine(ifstream& file)
{
    string line;

    while (getline(file, line))
    {
        if (line.size() > 0)
        {
            return line;
        }
    }

    return "";
}

Mesh* MeshLoader::Load(char* path)
{
    ifstream file(path);

    if (!file.good())
    {
        cerr << "Could not open mesh file: " << path << endl;
        return nullptr;
    }

    Mesh* mesh = new Mesh();
    string line;

    line = ReadUsefulLine(file);
    mesh->VertexCount = atoi(line.c_str());
    mesh->Vertices = new Vector3[mesh->VertexCount];

    for (int i = 0; i < mesh->VertexCount; i++)
    {
        vector<float> values = ReadNumbersFromLine(ReadUsefulLine(file));
        mesh->Vertices[i] = { values.size() > 0 ? values[0] : 0.0f,
                              values.size() > 1 ? values[1] : 0.0f,
                              values.size() > 2 ? values[2] : 0.0f };
    }

    line = ReadUsefulLine(file);
    mesh->TexCoordCount = atoi(line.c_str());
    mesh->TexCoords = new TexCoord[mesh->TexCoordCount];

    for (int i = 0; i < mesh->TexCoordCount; i++)
    {
        vector<float> values = ReadNumbersFromLine(ReadUsefulLine(file));
        mesh->TexCoords[i] = { values.size() > 0 ? values[0] : 0.0f,
                               values.size() > 1 ? values[1] : 0.0f };
    }

    line = ReadUsefulLine(file);
    mesh->NormalCount = atoi(line.c_str());
    mesh->Normals = new Vector3[mesh->NormalCount];

    for (int i = 0; i < mesh->NormalCount; i++)
    {
        vector<float> values = ReadNumbersFromLine(ReadUsefulLine(file));
        mesh->Normals[i] = { values.size() > 0 ? values[0] : 0.0f,
                             values.size() > 1 ? values[1] : 0.0f,
                             values.size() > 2 ? values[2] : 0.0f };
    }

    line = ReadUsefulLine(file);
    mesh->IndexCount = atoi(line.c_str());
    mesh->Indices = new GLushort[mesh->IndexCount];

    for (int i = 0; i < mesh->IndexCount; i += 3)
    {
        vector<float> values = ReadNumbersFromLine(ReadUsefulLine(file));
        mesh->Indices[i] = static_cast<GLushort>(values.size() > 0 ? values[0] : 0);
        mesh->Indices[i + 1] = static_cast<GLushort>(values.size() > 1 ? values[1] : 0);
        mesh->Indices[i + 2] = static_cast<GLushort>(values.size() > 2 ? values[2] : 0);
    }

    file.close();
    cout << path << " loaded successfully." << endl;
    return mesh;
}

void MeshLoader::Free(Mesh* mesh)
{
    if (mesh == nullptr)
    {
        return;
    }

    delete[] mesh->Vertices;
    delete[] mesh->TexCoords;
    delete[] mesh->Normals;
    delete[] mesh->Indices;
    delete mesh;
}
