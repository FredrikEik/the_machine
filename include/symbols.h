#ifndef THE_MACHINE_SYMBOLS_H
#define THE_MACHINE_SYMBOLS_H

#include <glm/vec4.hpp>
#include "texture.h"

enum class SymbolType
{
    // regular symbols
    Blue,
    Green,
    Purple,
    Red,
    Gold,

    // special symbols
    Wild,
    Scatter
};

class Symbol
{
public:
    Symbol(SymbolType type, const glm::vec4& color) : type(type), color(color) {}
    Symbol(SymbolType s_type, TextureType t_type) : type(s_type), texture_type(t_type){}

    SymbolType type;
    glm::vec4 color;

    [[nodiscard]] float get_symbol_odds() const { return odds; }
    void set_symbol_odds(const float value) { odds = value; }

    void set_texture_type(const TextureType t_type) { texture_type = t_type; }
    [[nodiscard]] TextureType get_texture_type() const { return texture_type; }

private:
    float odds{1.0f}; // 1 = 1 / total symbols (e.g., 1/5 symbols = 20% chance)
    TextureType texture_type{};
};

#endif //THE_MACHINE_SYMBOLS_H