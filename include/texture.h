#pragma once

#include <string>
enum class TextureType
{
    Jack,
    Queen,
    King,
    Ace,
    Dragon,
    Wild,
    Scatter
};

class texture
{
public:

    // Loads an image file and returns the OpenGL texture ID.
    unsigned int load_texture(const std::string& path);
};
