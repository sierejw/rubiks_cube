#include "CubieMesh.h"
#include "string.h"


Mesh GenerateCubieMesh(const Color colors[6]) {
    Mesh mesh = { 0 };
    mesh.vertexCount = 24;
    mesh.triangleCount = 12;
    const float height = 0.92f;
    const float width  = 0.92f;
    const float length = 0.92f;

    float vertices[] = {
        // Front Face 
        -width/2, -height/2,  length/2,     // (0, 0)  <-- Always the bottom left corner of the the face being drawn
         width/2, -height/2,  length/2,     // (1, 0)  <-- Follows in counterclockwise order
         width/2,  height/2,  length/2,     // (1, 1)
        -width/2,  height/2,  length/2,     // (0, 1)
        // Left Face
        -width/2, -height/2, -length/2,     // (0, 0)
        -width/2, -height/2,  length/2,     // (1, 0)
        -width/2,  height/2,  length/2,     // (1, 1)
        -width/2,  height/2, -length/2,     // (0, 1)
        // Back Face
         width/2, -height/2, -length/2,     // (0, 0)
        -width/2, -height/2, -length/2,     // (1, 0)
        -width/2,  height/2, -length/2,     // (1, 1)
         width/2,  height/2, -length/2,     // (0, 1)
        // Right Face
         width/2, -height/2,  length/2,     // (0, 0)
         width/2, -height/2, -length/2,     // (1, 0)
         width/2,  height/2, -length/2,     // (1, 1)
         width/2,  height/2,  length/2,     // (0, 1)
        // Top Face
        -width/2,  height/2,  length/2,     // (0, 0)
         width/2,  height/2,  length/2,     // (1, 0)
         width/2,  height/2, -length/2,     // (1, 1)
        -width/2,  height/2, -length/2,     // (0, 1)
        // Bottom Face
        -width/2, -height/2, -length/2,     // (0, 0)
         width/2, -height/2, -length/2,     // (1, 0)
         width/2, -height/2,  length/2,     // (1, 1)
        -width/2, -height/2,  length/2,     // (0, 1)
    };

    float texcoords[] = {
        // Front Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
        // Left Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
        // Back Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
        // Right Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
        // Top Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
        // Bottom Face
        0.0f, 0.0f,
        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f,
    };

    float normals[] = {
        // Front Face
         0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,  1.0f,
         0.0f,  0.0f,  1.0f,
        // Left Face
        -1.0f,  0.0f,  0.0f,
        -1.0f,  0.0f,  0.0f,
        -1.0f,  0.0f,  0.0f,
        -1.0f,  0.0f,  0.0f,
        // Back Face
         0.0f,  0.0f, -1.0f,
         0.0f,  0.0f, -1.0f,
         0.0f,  0.0f, -1.0f,
         0.0f,  0.0f, -1.0f,
        // Right Face
         1.0f,  0.0f,  0.0f,
         1.0f,  0.0f,  0.0f,
         1.0f,  0.0f,  0.0f,
         1.0f,  0.0f,  0.0f,
        // Top Face
         0.0f,  1.0f,  0.0f,
         0.0f,  1.0f,  0.0f,
         0.0f,  1.0f,  0.0f,
         0.0f,  1.0f,  0.0f,
        // Bottom Face
         0.0f, -1.0f,  0.0f,
         0.0f, -1.0f,  0.0f,
         0.0f, -1.0f,  0.0f,
         0.0f, -1.0f,  0.0f
    };

    mesh.vertices = (float*) MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    memcpy(mesh.vertices, vertices, mesh.vertexCount * 3 * sizeof(float));

    mesh.texcoords = (float*) MemAlloc(mesh.vertexCount * 2 * sizeof(float));
    memcpy(mesh.texcoords, texcoords, mesh.vertexCount * 2 * sizeof(float));

    mesh.normals = (float*) MemAlloc(mesh.vertexCount * 3 * sizeof(float));
    memcpy(mesh.normals, normals, mesh.vertexCount * 3 * sizeof(float));

    mesh.colors = (unsigned char*) MemAlloc(mesh.vertexCount * 4 * sizeof(unsigned char));
    const int faceCount = 6;
    // 6 Faces = 4 vertexes per face = 4 rgba per vertex
    for (int i = 0; i < faceCount; i++) {
        for (int j = 0; j < 4; j++) {
            int idx = (i * 4 + j) * 4; 
            mesh.colors[idx + 0] = colors[i].r;
            mesh.colors[idx + 1] = colors[i].g;
            mesh.colors[idx + 2] = colors[i].b;
            mesh.colors[idx + 3] = colors[i].a;
        }
    }

    // indices = 2 triangles drawn per face, in counter clockwise manner
    // (0, 1, 2), (0, 2, 3)
    const int indicesCount = faceCount * 2 * 3;
    mesh.indices = (unsigned short*) MemAlloc(indicesCount * sizeof(unsigned short));
    int k = 0;

    for (int i = 0; i < indicesCount; i += 6) {
        mesh.indices[i]     = 4 * k;
        mesh.indices[i + 1] = 4 * k + 1;
        mesh.indices[i + 2] = 4 * k + 2;
        mesh.indices[i + 3] = 4 * k;
        mesh.indices[i + 4] = 4 * k + 2;
        mesh.indices[i + 5] = 4 * k + 3;
        k++;
    }

    UploadMesh(&mesh, false);
    return mesh;
    
}