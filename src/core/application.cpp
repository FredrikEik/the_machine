#include "application.h"
#include <chrono>

Application::Application(const int width, const int height, const char* title)
    : window(width, height, title), renderer(width, height)
{
    game.initialize();
}

void Application::run()
{
    // Track previous spacebar state for simple debounce
    bool space_was_pressed = false;

    auto last_time = std::chrono::high_resolution_clock::now();

    while (!window.should_terminate())
    {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = now - last_time;
        float delta_ms = static_cast<float>(elapsed.count());
        last_time = now;

        // Advance any running game animations
        game.update_animations(delta_ms);

        renderer.clear();

        bool wireframe = false;

        if (game.get_background_mesh())
        {
            /* TODO: No hardcoding of background here */
            renderer.draw(*game.get_background_mesh(), glm::mat4(1.0f), game.get_background_mesh()->get_shader_type(),
                     glm::vec4(0.0, 0.5, 0.2, 1.0),  wireframe);
        }

        for (const auto& cell : game.get_cells())
        {
            if (cell.mesh && cell.symbol)
            {
                renderer.draw(*cell.mesh, cell.model_matrix, cell.mesh->get_shader_type(), cell.symbol->color, wireframe);
            }
        }

        window.swap_buffers();
        window.poll_events();

        // Input handling: debounce spacebar for spin
        GLFWwindow* native = window.get_native_window();
        const int space_state = glfwGetKey(native, GLFW_KEY_SPACE);
        const bool space_is_pressed = (space_state == GLFW_PRESS);

        // Trigger spin on edge: RELEASED -> PRESSED
        if (space_is_pressed && !space_was_pressed && !game.is_animating())
        {
            game.spin(10);
        }
        space_was_pressed = space_is_pressed;

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> frame_elapsed = end - now;
        const float ms = static_cast<float>(frame_elapsed.count());
        std::string performance = game.get_title() + " | Frame Time: " + std::to_string(ms) + " ms | Credits: " +
                                                      std::to_string(game.get_total_balance());
        window.set_title(performance.c_str());
    }
}
