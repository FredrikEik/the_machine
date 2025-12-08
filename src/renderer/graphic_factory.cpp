#include "graphic_factory.h"

GeometryData MeshFactory::create_square(float width, float height)
{
    GeometryData data;
    data.width = width;
    data.height = height;

    data.vertices = {
        -data.width, -data.height, // 0
         data.width, -data.height, // 1
         data.width,  data.height, // 2
        -data.width,  data.height  // 3
    };
    data.texcoords = {
        0.0f, 0.0f, // 0
        1.0f, 0.0f, // 1
        1.0f, 1.0f, // 2
        0.0f, 1.0f  // 3
    };

    data.indices = {
        0, 1, 2,
        2, 3, 0
    };

    return data;
}