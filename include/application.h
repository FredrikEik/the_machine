#ifndef THE_MACHINE_APPLICATION_H
#define THE_MACHINE_APPLICATION_H
#include "window.h"
#include "renderer.h"
#include "game.h"

class Application
{
public:

    Application(int width, int height, const char* title);
    ~Application() = default;

    void run();

private:

    Window window;
    Renderer renderer;
    Game game;
};


#endif //THE_MACHINE_APPLICATION_H