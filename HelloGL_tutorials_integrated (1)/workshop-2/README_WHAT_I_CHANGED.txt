I have now put the tutorial work directly inside the real HelloGL project.

Open this file in Visual Studio:
HelloGL.sln

Main files changed/added:
- HelloGL.cpp / HelloGL.h
- Structures.h
- MeshLoader.cpp / MeshLoader.h
- Texture2D.cpp / Texture2D.h
- SceneObject.cpp / SceneObject.h
- Cube.cpp / Cube.h
- Pyramid.cpp / Pyramid.h
- LinkedList.cpp / LinkedList.h
- BinaryTreeExample.cpp / BinaryTreeExample.h
- cube.txt

What is included:
1. File IO
   - cube.txt is loaded through MeshLoader.

2. Mesh structure
   - Vertices, TexCoords, Normals and Indices are stored in a Mesh struct.

3. Inheritance / Polymorphism
   - SceneObject is the base class.
   - Cube inherits from SceneObject.
   - Draw() and Update() are virtual.

4. Texturing
   - Texture2D class added.
   - A checker texture is generated so the project works even without a raw texture file.

5. Lighting / Materials
   - GL_LIGHTING and GL_LIGHT0 are enabled.
   - Normals are loaded from cube.txt.
   - Cube has material values.

6. Linked List
   - Scene objects are stored in LinkedList instead of only being manually drawn one by one.

7. Binary Tree
   - BinaryTreeExample runs in the console and prints pre-order, in-order and post-order traversal.

Controls:
- W/S moves camera forward/back
- A/D moves camera left/right

If Visual Studio asks to retarget the project, accept it.
