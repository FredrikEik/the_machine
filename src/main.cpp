#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <chrono>
#include <sstream>
#include <fstream>
#include "application.h"

int main()
{
    const std::string load_game = "The Machine";

    try
    {
        Application app(1920, 1080, load_game.c_str());
        app.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}