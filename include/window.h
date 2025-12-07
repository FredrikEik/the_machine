#ifndef THE_MACHINE_WINDOW_H
#define THE_MACHINE_WINDOW_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdexcept>

class Window
{

public:
    Window(int width, int height, const char* title);
    ~Window();

    [[nodiscard]] bool should_terminate() const { return glfwWindowShouldClose(main_window); }
    void init_window(int width, int height, const char* title);
    GLFWwindow* get_native_window() const;
    void swap_buffers();
    void poll_events();
    void set_title(const char* title) const;

private:
    GLFWwindow* main_window = nullptr;

};


#endif //THE_MACHINE_WINDOW_H