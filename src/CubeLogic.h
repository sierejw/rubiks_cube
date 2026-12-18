#pragma once

enum {
    CUBIECOUNT = 27
};

typedef enum {
    FRONTF,
    LEFTF,
    BACKF,
    RIGHTF,
    TOPF,
    BOTTOMF,
    FACECOUNT
} Faces;

typedef enum {
    CLOCKWISE,
    COUNTERCLOCKWISE
} Direction;

typedef struct {
    int segment[FACECOUNT][9];
} Cube;