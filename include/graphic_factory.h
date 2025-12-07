//
// Created by feiksoegnen on 26.11.2025.
//

#pragma once
#include "geometry.h"

struct MeshFactory
{
    static GeometryData create_square(float w = 1.0, float h = 1.0);
};

struct GridFactory
{
    static GeometryData create_grid(int rows, int cols, float size, float height);
};
