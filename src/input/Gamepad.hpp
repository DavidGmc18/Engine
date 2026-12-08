#pragma once

#include "types.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <optional>
#include <vector>

struct Gamepad {
    SDL_JoystickID id;
    SDL_Gamepad* handle;
    float get_axis(SDL_GamepadAxis axis) const;
};

class GamepadManager {
    std::vector<Gamepad> gamepads;
    std::optional<usize> active;

public:
    GamepadManager();
    ~GamepadManager();

    void handle_event(const SDL_Event& event);

    const Gamepad* get_active();
};