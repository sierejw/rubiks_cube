#include "CubeLogic.h"
#include <string.h>

void RotateFace(Cube* cube, Faces face, Direction direction) {
    int temp[FACECOUNT][9] = {0};
    memcpy(temp, cube->segment, sizeof(cube->segment));

    switch (direction) {
    case CLOCKWISE:
        cube->segment[face][0] = temp[face][6];
        cube->segment[face][1] = temp[face][3];
        cube->segment[face][2] = temp[face][0];     
        cube->segment[face][3] = temp[face][7];
        cube->segment[face][4] = temp[face][4];
        cube->segment[face][5] = temp[face][1];
        cube->segment[face][6] = temp[face][8];
        cube->segment[face][7] = temp[face][5];
        cube->segment[face][8] = temp[face][2];
        break;
    case COUNTERCLOCKWISE:
        cube->segment[face][0] = temp[face][2];
        cube->segment[face][1] = temp[face][5];
        cube->segment[face][2] = temp[face][8];
        cube->segment[face][3] = temp[face][1];
        cube->segment[face][4] = temp[face][4];
        cube->segment[face][5] = temp[face][7];
        cube->segment[face][6] = temp[face][0];
        cube->segment[face][7] = temp[face][3];
        cube->segment[face][8] = temp[face][6];
        break;
    default:
        break;
    }
    return;
}