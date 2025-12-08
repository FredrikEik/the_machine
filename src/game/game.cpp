#include "game.h"
#include "graphic_factory.h"
#include "texture.h"
#include <iostream>
#include <random>
#include <thread>

// helper
static const char* symbol_type_name(SymbolType type)
{
    switch (type)
    {
    case SymbolType::Blue:   return "Jack";
    case SymbolType::Green:  return "Queen";
    case SymbolType::Purple: return "King";
    case SymbolType::Red:    return "Ace";
    case SymbolType::Gold:   return "Dragon";
    case SymbolType::Wild:   return "Wild";
    case SymbolType::Scatter:return "Scatter";

    default:                 return "Unknown";
    }
}


Game::Game() = default;

void Game::initialize_background()
{
    GeometryData rectangle = MeshFactory::create_square(1.f, .6f);
    background_mesh = std::make_unique<Mesh>(rectangle);
    background_mesh->set_shader_type(ShaderType::Background);
}

void Game::initialize_symbols()
{
    // Simple symbol palette (regular symbols only for now)
    // Load jack.png texture for Blue
    texture tex;
    jack_texture = tex.load_texture("../src/utils/textures/jack.png");
    queen_texture = tex.load_texture("../src/utils/textures/queen.png");
    king_texture = tex.load_texture("../src/utils/textures/king.png");
    ace_texture = tex.load_texture("../src/utils/textures/ace.png");
    dragon_texture = tex.load_texture("../src/utils/textures/dragon.png");

    wild_texture = tex.load_texture("../src/utils/textures/wild.png");
    scatter_texture = tex.load_texture("../src/utils/textures/scatter.png");

    /* regular symbols */
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Blue, TextureType::Jack));
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Green, TextureType::Queen));
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Purple, TextureType::King));
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Red, TextureType::Ace));
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Gold, TextureType::Dragon));

    /* special symbols */
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Wild, TextureType::Wild));
    symbols.emplace_back(std::make_shared<Symbol>(SymbolType::Scatter, TextureType::Scatter));

    /* set custom odds for each symbol type */
    for (const auto& s : symbols)
    {
        if (s->type == SymbolType::Gold)
        {
            s->set_symbol_odds(0.3f);
        }
        else if (s->type == SymbolType::Purple)
        {
            s->set_symbol_odds(0.8f);
        }
        else if (s->type == SymbolType::Red)
        {
            s->set_symbol_odds(0.6f);
        }
        else if (s->type == SymbolType::Green)
        {
            s->set_symbol_odds(.8f);
        }
        else if (s->type == SymbolType::Blue)
        {
            s->set_symbol_odds(.8f);
        }
        else if (s->type == SymbolType::Wild)
        {
            s->set_symbol_odds(.5f);
            s->set_wild(true);
        }
        else if (s->type == SymbolType::Scatter)
        {
            s->set_symbol_odds(.8f);
        }
    }
}

void Game::initialize_cells()
{
    slot_cells.clear();
    slot_cells.reserve(rows * cols);

    // Base rectangle geometry reused for all cells
    GeometryData rect = MeshFactory::create_square(0.1f, 0.1f);

    // Layout parameters (tweak as you like)
    constexpr float spacingX = 0.3f;
    constexpr float spacingY = 0.3f;

    // Center the grid around origin, for example
    constexpr float offsetX = -(cols - 1) * 0.5f * spacingX;
    constexpr float offsetY = -(rows - 1) * 0.5f * spacingY;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            SlotCell cell;

            cell.mesh = std::make_unique<Mesh>(rect);
            cell.mesh->set_shader_type(ShaderType::Texture);

            // Position calculation
            float x = offsetX + c * spacingX;
            float y = offsetY + (rows - 1 - r) * spacingY;

            cell.model_matrix = glm::mat4(1.0f);
            cell.model_matrix = glm::translate(cell.model_matrix,
                                               glm::vec3(x, y, 0.0f));
            cell.should_pulse = true;

            slot_cells.push_back(std::move(cell));
        }
    }

    // After creating cells, assign symbols for the first time. do not check for winnings here
    // update_cells(false);
}

int Game::pick_valid_symbol_for_reel(int reel_index, const std::vector<float>& weights,
                                     const bool has_scatter_on_reel[cols], const bool bonus_round)
{
    // Keep sampling from the weighted distribution until we hit a symbol
    // that satisfies both the Wild and Scatter constraints for this reel.
    while (true)
    {
        const int symbol_idx = rng.random_weighted_index(weights);
        const auto& symbol = symbols[symbol_idx];
        const SymbolType type = symbol->type;

        // Rule 1: Wild cannot be on reel 1 or 5 (indices 0 and cols - 1)
        if (type == SymbolType::Wild && (reel_index == 0 || reel_index == cols - 1))
        {
            continue; // reject and resample
        }
        // Rule 2: Only one Scatter per reel
        if ((type == SymbolType::Scatter && has_scatter_on_reel[reel_index]) ||
            (type == SymbolType::Scatter && bonus_round))
        {
            continue; // reject and resample
        }

        return symbol_idx; // valid for this reel
    }
}

void Game::update_cells(bool bonus_round)
{
    if (symbols.empty() || slot_cells.empty())
    {
        return;
    }

    // Build weight vector once from symbol odds
    std::vector<float> weights;
    weights.reserve(symbols.size());
    for (const auto& s : symbols)
    {
        weights.push_back(s->get_symbol_odds());
    }

    // Track whether each reel already has a Scatter assigned
    bool has_scatter_on_reel[cols] = { false, false, false, false, false };
    int total_scatters = 0;

    // Helper: map TextureType to concrete OpenGL texture ID
    auto get_texture_id_for_type = [this](const TextureType t) -> unsigned int
    {
        switch (t)
        {
        case TextureType::Jack:
            return jack_texture;
        case TextureType::Queen:
            return queen_texture;
        case TextureType::King:
            return king_texture;
        case TextureType::Ace:
            return ace_texture;
        case TextureType::Dragon:
            return dragon_texture;
        case TextureType::Wild:
            return wild_texture;
        case TextureType::Scatter:
            return scatter_texture;

        default:
            return 0;
        }
    };

    // Assign symbols to each cell with Wild / Scatter constraints
    for (int index = 0; index < static_cast<int>(slot_cells.size()); ++index)
    {
        auto& cell = slot_cells[index];

        // Determine which reel this cell belongs to (0..cols-1)
        const int reel_index = index % cols;

        // Use helper to pick a valid symbol index for this reel
        int symbol_idx = pick_valid_symbol_for_reel(reel_index, weights, has_scatter_on_reel, bonus_round);

        // In normal round, reset wild tracking for this index
        if (!bonus_round)
        {
            has_wild_on_index[index] = false;
        }
        // In bonus, if this index was previously wild, force it to wild again
        if (bonus_round && has_wild_on_index[index])
        {
            symbol_idx = keep_wild_sticky();
        }

        cell.symbol = symbols[symbol_idx];

        // If we just placed a Scatter, remember it for this reel
        if (cell.symbol->type == SymbolType::Scatter)
        {
            has_scatter_on_reel[reel_index] = true;
            total_scatters++;
        }
        else if (cell.symbol->type == SymbolType::Wild && bonus_round)
        {
            has_wild_on_index[index] = true;
        }

        if (!cell.mesh || !cell.symbol)
            continue;

        // Configure mesh render state from symbol once per assignment
        const TextureType t_type = cell.symbol->get_texture_type();
        const unsigned int tex_id = get_texture_id_for_type(t_type);

        cell.mesh->set_shader_type(ShaderType::Texture);
        cell.mesh->set_texture_id(tex_id);
    }

    if (!bonus_round)
    bonus_active = check_for_bonus(total_scatters);

}

int Game::keep_wild_sticky() const
{

    // Find the index in 'symbols' that corresponds to SymbolType::Wild
    for (int i = 0; i < static_cast<int>(symbols.size()); ++i)
    {
        if (symbols[i]->type == SymbolType::Wild)
        {
            return i;
        }
    }
    // Fallback: no wild symbol defined; keep existing symbol
    return 0;
}

bool Game::check_for_bonus(const int scatters)
{
    if (scatters >= 2)
    {
        tease_special_feature = true;
    }
    if (scatters >= 3)
    {
        bonus_active = true;
        switch (scatters)
        {
            case 3:
                bonus_spins_remaining = 10;
                break;
            case 4:
                bonus_spins_remaining = 15;
                break;
            case 5:
                bonus_spins_remaining = 20;
                break;
            default:
                bonus_spins_remaining = 10;
        }
        std::cout << "Bonus round triggered! you won " << bonus_spins_remaining << " free spins!\n";
        return true;
    }

    return false;
}


void Game::update_animations(float delta_time_ms)
{
    update_reel_animation(delta_time_ms);
    update_pulse(delta_time_ms);
}

void Game::update_reel_animation(float delta_time_ms)
{
    if (!reel_state.active)
        return;

    reel_state.time_ms += delta_time_ms;

    // Parameters
    constexpr float reel_interval_fast   = 300.0f;  // delay between reel pop-ins
    constexpr float reel_interval_slow = 600.0f;  // delay before last reel pop-in
    constexpr float fast_pop_ms        = 50.0f;  // normal reels pop-in duration
    constexpr float slow_pop_ms        = 150.0f;  // last reel tease duration
    constexpr float min_scale          = 0.0f;
    constexpr float max_scale          = 1.0f;

    const std::size_t reel_count = reel_state.reels.size();

    for (std::size_t i = 0; i < reel_count; ++i)
    {
        float pop_duration_ms = 0;
        float start_time = 0;
        const bool is_last_reel = (i == reel_count - 1);
        if (is_last_reel && tease_special_feature)
        {
            pop_duration_ms = slow_pop_ms;
            start_time= static_cast<float>(i) * reel_interval_slow;
        }
        else
        {
            pop_duration_ms = fast_pop_ms;
            start_time= static_cast<float>(i) * reel_interval_fast;
        }

        const float local_time = reel_state.time_ms - start_time;

        float scale = 0.0f;
        if (local_time <= 0.0f)
        {
            // Not started yet: keep hidden
            scale = min_scale;
        }
        else if (local_time < pop_duration_ms)
        {
            // Animate scale from 0 -> 1 over pop_duration_ms
            float t = local_time / pop_duration_ms;
            scale   = min_scale + (max_scale - min_scale) * t;
        }
        else
        {
            // Fully visible
            scale = max_scale;
        }

        // Apply this scale to all symbols in this reel
        const auto& reel = reel_state.reels[i];
        for (int idx : reel.symbol_indices)
        {
            if (idx < 0 || idx >= static_cast<int>(slot_cells.size()))
                continue;

            auto& cell = slot_cells[idx];

            int r = idx / cols;
            int c = idx % cols;

            constexpr float spacingX = 0.3f;
            constexpr float spacingY = 0.3f;
            constexpr float offsetX  = -(cols - 1) * 0.5f * spacingX;
            constexpr float offsetY  = -(rows - 1) * 0.5f * spacingY;

            float x = offsetX + c * spacingX;
            float y = offsetY + (rows - 1 - r) * spacingY;

            cell.model_matrix = glm::mat4(1.0f);
            cell.model_matrix = glm::translate(cell.model_matrix, glm::vec3(x, y, 0.0f));
            cell.model_matrix = glm::scale(cell.model_matrix, glm::vec3(scale, scale, 1.0f));
        }
    }

    // Determine if the animation is done (based on last reel timing)

    const float last_reel_start = tease_special_feature ? (static_cast<float>(reel_count - 1) * reel_interval_slow)
                                                        : (static_cast<float>(reel_count - 1) * reel_interval_fast);
    const float last_reel_end = tease_special_feature ? (last_reel_start + slow_pop_ms)
                                                      : (last_reel_start + fast_pop_ms);
    if (reel_state.time_ms > last_reel_end)
    {
        reel_state.active  = false;
        reel_state.time_ms = 0.0f;
        tease_special_feature = false;
        std::cout << "Reel animation completed, reset teasing.\n";
    }
}

void Game::update_pulse(float delta_time_ms)
{
    if (!pulsing_state.active || reel_state.active)
        return;

    const float total_duration_per_pulse = 600.0f;  // duration of one up+down
    const float half_duration            = total_duration_per_pulse * 0.5f;
    const float max_scale                = 1.2f;

    // Advance global pulse time
    pulsing_state.time_ms += delta_time_ms;

    // Overall animation length = per-pulse duration * repetitions
    const float total_animation_ms = total_duration_per_pulse *
                                     static_cast<float>(std::max(1, pulsing_state.repetitions));

    if (pulsing_state.time_ms > total_animation_ms)
    {
        // End of all repetitions
        pulsing_state.time_ms = 0.0f;
        pulsing_state.active  = false;
        pulsing_state.indices.clear();
        pulsing_state.repetitions = 0;
        return;
    }

    // Compute time within the current pulse cycle
    float cycle_time = std::fmod(pulsing_state.time_ms, total_duration_per_pulse);
    float t          = cycle_time / half_duration; // 0..2 within this cycle

    // Scale goes 1 -> max_scale -> 1 for each cycle
    float scale;
    if (t <= 1.0f)
    {
        scale = 1.0f + (max_scale - 1.0f) * t;   // up
    }
    else
    {
        float t2 = t - 1.0f;
        scale = max_scale - (max_scale - 1.0f) * t2; // down
    }

    // Apply scale to all pulsing indices
    for (int idx : pulsing_state.indices)
    {
        if (idx < 0 || idx >= static_cast<int>(slot_cells.size()))
            continue;

        auto& cell = slot_cells[idx];

        if (cell.should_pulse)
        {
            // Rebuild model_matrix from grid position
            int r = idx / cols;
            int c = idx % cols;

            constexpr float spacingX = 0.3f;
            constexpr float spacingY = 0.3f;
            constexpr float offsetX  = -(cols - 1) * 0.5f * spacingX;
            constexpr float offsetY  = -(rows - 1) * 0.5f * spacingY;

            float x = offsetX + c * spacingX;
            float y = offsetY + (rows - 1 - r) * spacingY;

            cell.model_matrix = glm::mat4(1.0f);
            cell.model_matrix = glm::translate(cell.model_matrix, glm::vec3(x, y, 0.0f));
            cell.model_matrix = glm::scale(cell.model_matrix, glm::vec3(scale, scale, 1.0f));
        }
    }
}


void Game::start_pulse_for_line(const std::vector<int>& line_indices, int repetitions)
{
    // If a pulse is already active, extend the set of pulsing indices
    for (int idx : line_indices)
    {
        if (idx < 0 || idx >= static_cast<int>(slot_cells.size()))
            continue;

        // Avoid duplicates
        if (std::find(pulsing_state.indices.begin(), pulsing_state.indices.end(), idx) == pulsing_state.indices.end())
        {
            pulsing_state.indices.push_back(idx);
            pulsing_state.repetitions = std::max(pulsing_state.repetitions, repetitions);           }
        }

        // If this is the first time we start a pulse this spin, reset time
        if (!pulsing_state.active)
        {
            pulsing_state.time_ms = 0.0f;
            pulsing_state.active = true;
        }
}

int Game::evaluate_line(std::vector<SlotCell>& cells, const std::vector<int>& line_indices, int bet, int line_id)
{
    if (line_indices.size() < 3)
    {
        return 0; // cannot have a 3+ match on shorter lines
    }

    SlotCell& first_cell = cells[line_indices[0]];
    if (!first_cell.symbol)
    {
        return 0;
    }

    const SymbolType first_type = first_cell.symbol->type;

    // Count how many consecutive symbols from the left match the first symbol
    int streak_length = 1;
    for (std::size_t i = 1; i < line_indices.size(); ++i)
    {
        SlotCell& cell = cells[line_indices[i]];
        if (!cell.symbol || cell.symbol->type != first_type && !cell.symbol->wild())
        {
            break; // streak ends here
        }
        ++streak_length;
    }

    // Only pay for streaks of length 3, 4, or 5
    if (streak_length < 3)
    {
        return 0;
    }

    // Build the exact winning segment: only the first streak_length indices
    std::vector<int> winning_segment;
    winning_segment.reserve(streak_length);
    for (int i = 0; i < streak_length; ++i)
    {
        winning_segment.push_back(line_indices[i]);
    }

    int length_multiplier = 0;
    float base_multiplier = 0.0f;

    switch (first_type)
    {
    case SymbolType::Blue:
        base_multiplier = 0.5f;
        if (streak_length == 3) length_multiplier = 1;
        else if (streak_length == 4) length_multiplier = 2;
        else if (streak_length == 5) length_multiplier = 20;
        break;
    case SymbolType::Green:
        base_multiplier = 0.5f;
        if (streak_length == 3) length_multiplier = 1;
        else if (streak_length == 4) length_multiplier = 2;
        else if (streak_length == 5) length_multiplier = 20;
        break;
    case SymbolType::Purple:
        base_multiplier = 1; // low-paying symbols
        if (streak_length == 3) length_multiplier = 1;
        else if (streak_length == 4) length_multiplier = 2;
        else if (streak_length == 5) length_multiplier = 20;
        break;
    case SymbolType::Red:
        base_multiplier = 2; // low-paying symbols
        if (streak_length == 3) length_multiplier = 1;
        else if (streak_length == 4) length_multiplier = 10;
        else if (streak_length == 5) length_multiplier = 50;
        break;
    case SymbolType::Gold:
        base_multiplier = 5; // low-paying symbols
        if (streak_length == 3) length_multiplier = 1;
        else if (streak_length == 4) length_multiplier = 10;
        else if (streak_length == 5) length_multiplier = 100;
        break;
    default:
        base_multiplier = 0.0f; // Wild/Scatter or unknown not handled yet
        break;
    }

    if (length_multiplier == 0 || base_multiplier == 0.0f)
    {
        return 0;
    }

    float total_multiplier = base_multiplier * static_cast<float>(length_multiplier);
    int payout = static_cast<int>(bet * total_multiplier);
    if (payout > 0)
    {
        std::cout << "Won " << payout << " on line " << line_id
            << " (streak_length=" << streak_length
            << ", symbol=" << symbol_type_name(first_type) << ")\n";

        int reps = 0;
        switch (streak_length)
        {
        case 3:
            reps = 3;
            break;
        case 4:
            tease_special_feature = true;
            std::cout << "Teasing!!!!\n";
            reps = 4;
            break;
        case 5:
            reps = 5;
            break;

        default: reps = 1; break;
        }

        // Only pulse the exact winning segment, not the entire line
        start_pulse_for_line(winning_segment, reps);
    }

    return payout;
}

int Game::check_winning_combinations(std::vector<SlotCell>& cells)
{
    int winnings = 0;
    int bet = 10; // hardcoded bet for now

    const std::vector lines = {
        &line1, &line2, &line3,
        &line4, &line5, &line6,
        &line7, &line8, &line9,
        &line10
    };


    for (int i = 0; i < static_cast<int>(lines.size()); ++i)
    {
        const auto& line = *lines[i];
        for (int idx : line)
        {
            cells[idx];
        }

        winnings += evaluate_line(cells, line, bet, i + 1);
    }

    return winnings;
}


void Game::spin(const int credits)
{
    if (!bonus_active)
    {
        if (total_credits < credits)
        {
            std::cout << "Insufficient balance to spin. Current balance: " << total_credits << "\n";
            return;
        }

        total_credits -= credits;
        std::cout << "Spinning... for: " << credits << std::endl;
    }
    else
    {
        // In bonus round, decrement remaining spins
        if (bonus_spins_remaining > 1)
        {
            bonus_spins_remaining--;
            std::cout << "Bonus spin! Spins remaining: " << bonus_spins_remaining << "\n";
        }
        else
        {
            bonus_active = false;
            std::cout << "Bonus complete, you won " << total_bonus_won << " during the bonus round!\n";
            total_bonus_won = 0;
        }
    }
    update_cells(bonus_active);

    // Start reel reveal animation for this spin
    reel_state.active  = true;
    reel_state.time_ms = 0.0f;

    int win = check_winning_combinations(slot_cells);

    if (win > 0)
    {
        std::cout << "You won " << win << std::endl;
    }
    total_credits += win;
    if (bonus_active)
    {
        total_bonus_won += win;
    }
    std::cout << "Credits: " << total_credits << std::endl;
}

void Game::initialize_reels()
{
    // reel 1:
    reel_state.reels[0].symbol_indices = {0, 5, 10};
    // reel 2:
    reel_state.reels[1].symbol_indices = {1, 6, 11};
    // reel 3:
    reel_state.reels[2].symbol_indices = {2, 7, 12};
    // reel 4:
    reel_state.reels[3].symbol_indices = {3, 8, 13};
    // reel 5:
    reel_state.reels[4].symbol_indices = {4, 9, 14};
}
void Game::initialize()
{
    initialize_background();
    initialize_symbols();
    initialize_reels();
    initialize_cells();

    std::cout << "Welcome and Good luck!\n Starting balance: " << total_credits << "\n";
}