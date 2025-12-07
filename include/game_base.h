
#ifndef THE_MACHINE_GAME_BASE_H
#define THE_MACHINE_GAME_BASE_H

/* TODO: Abstract base class for a game */

class GameBase
{
    public:
        GameBase() = default;
        virtual ~GameBase() = default;

        virtual void initialize() = 0;
        virtual const char* get_title() const = 0;

};

#endif //THE_MACHINE_GAME_BASE_H