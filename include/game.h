#pragma once
#include <string>
#include <memory>
#include <vector>

#include "mesh.h"
#include "geometry.h"
#include "rng.h"
#include "texture.h"

struct PulseState
{
    std::vector<int> indices;
    int repetitions{0};
    float time_ms{0.0f};
    bool active{false};
};

struct Reel
{
    std::vector<int> symbol_indices{3};
    float position_offset{0.0f}; // for animation
};

struct ReelState
{
    std::vector<Reel> reels{5};
    float time_ms{0.0f};
    bool active{false};
};


class Game
{
public:
    Game();
    void spin(int credits);
    void initialize();

    // Called once per frame to advance any running animations
    void update_animations(float delta_time_ms);

    std::string get_title() const { return title; }
    Mesh *get_background_mesh() const { return background_mesh.get(); }
    const std::vector<SlotCell>& get_cells() const { return slot_cells; }
    int get_rows() const { return rows; }
    int get_cols() const { return cols; }

    [[nodiscard]] int get_total_balance() const { return total_credits; }
    [[nodiscard]] bool is_animating() const { return pulsing_state.active || reel_state.active; }

private:

    /* startup */
    void initialize_background();
    void initialize_cells();
    void initialize_symbols();
    void initialize_reels();

    /* handle game logic */
    void update_cells(bool bonus_round);
    int evaluate_line(std::vector<SlotCell>& cells, const std::vector<int>& line_indices, int bet, int line_id);
    int check_winning_combinations(std::vector<SlotCell>& cells);
    bool check_for_bonus(int scatters);


    /* animations */
    void start_pulse_for_line(const std::vector<int>& line_indices, int repetitions);
    void update_pulse(float delta_time_ms);
    void update_reel_animation(float delta_time_ms);

    const std::string title{"The Machine"};

    static constexpr int rows = 3;
    static constexpr int cols = 5;

    std::unique_ptr<Mesh> background_mesh;
    std::vector<SlotCell> slot_cells;
    std::vector<std::shared_ptr<Symbol>> symbols;

    // hardcoded balance for now
    int total_credits{1000};

    RNG rng; // random engine instance used by the game

    /* | 0 | 1 | 2 | 3 | 4 |
       | 5 | 6 | 7 | 8 | 9 |
       |10 |11 |12 |13 |14 | */

    std::vector<int> line1{ 0, 1, 2, 3, 4 }, line2{ 5, 6, 7, 8, 9 }, line3{ 10, 11, 12, 13, 14 },
                     line4{ 0, 6, 12, 8, 4 }, line5{ 10, 6, 2, 8, 14 }, line6{ 0, 1, 7, 13, 14 },
                     line7{ 10, 11, 7, 3, 4 }, line8{ 5, 1, 2, 3, 9 }, line9{ 5, 11, 12, 13, 9 },
                     line10{ 5, 11, 7, 3, 9 };

    // Animation state: which cells are pulsing and how far along the animation is

    PulseState pulsing_state;
    ReelState reel_state;

    bool tease_special_feature{false};

    unsigned int jack_texture{};
    unsigned int queen_texture{};
    unsigned int king_texture{};
    unsigned int ace_texture{};
    unsigned int dragon_texture{};
    unsigned int wild_texture{};
    unsigned int scatter_texture{};

    bool bonus_active{false};
    int bonus_spins_remaining{};
    int total_bonus_won{};

    bool has_wild_on_index[rows * cols] = { false };

    /* helper functions */
    int pick_valid_symbol_for_reel(int reel_index,
                           const std::vector<float>& weights,
                           const bool has_scatter_on_reel[cols], bool bonus_round);
    int keep_wild_sticky() const;

};
