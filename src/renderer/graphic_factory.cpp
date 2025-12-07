#include "graphic_factory.h"

GeometryData MeshFactory::create_square(float width, float height)
{
    GeometryData data;
    data.width = width;
    data.height = height;

    data.vertices = {
        -data.width, -data.height,
         data.width, -data.height,
         data.width,  data.height,
        -data.width,  data.height
    };

    data.indices = {
        0, 1, 2,
        2, 3, 0
    };

    return data;
}