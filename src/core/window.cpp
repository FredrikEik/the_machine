#include "window.h"
#include <iostream>

Window::Window(int width, int height, const char* title)
{
    std::cout << "Window constructor called.\n";
    if (!glfwInit())
    {
        throw std::runtime_error("Failed to initialize GLFW");
    }
    init_window(width, height, title);
}

Window::~Window()
{
    std::cout << "Window destructor called.\n";
    if (main_window)
    {
        glfwDestroyWindow(main_window);
    }

    glfwTerminate();
}

void Window::init_window(int width, int height, const char* title)
{
    main_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!main_window)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create window");
    }

    glfwMakeContextCurrent(main_window);
}

void Window::swap_buffers()
{
    glfwSwapBuffers(main_window);
}

void Window::poll_events()
{
    glfwPollEvents();
}

GLFWwindow* Window::get_native_window() const
{
    return main_window;
}

void Window::set_title(const char* title) const
{
    glfwSetWindowTitle(main_window, title);
}
