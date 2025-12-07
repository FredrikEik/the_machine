#ifndef THE_MACHINE_SYMBOLS_H
#define THE_MACHINE_SYMBOLS_H

#include <glm/vec4.hpp>

enum class SymbolType
{
    // regular symbols
    Blue,
    Green,
    Purple,
    Red,
    Gold,

    // special symbols
    // Wild = 100,
    // Scatter,
};

class Symbol
{
public:

    Symbol(SymbolType type, const glm::vec4& color) : type(type), color(color) {}
    SymbolType type;
    glm::vec4 color;

    [[nodiscard]] float get_symbol_odds() const { return odds; }

    /* for setting custom odds, e.g., for special cases like bonus */
    void set_symbol_odds(const float value) { odds = value; }

private:
    float odds{1.0f}; // 1 = 1 / total symbols (e.g., 1/5 symbols = 20% chance)

};

#endif //THE_MACHINE_SYMBOLS_H