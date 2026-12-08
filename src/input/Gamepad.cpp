#include "Gamepad.hpp"
#include "types.hpp"
#include <SDL3/SDL_gamepad.h>
#include <cmath>
#include <cstdlib>

constexpr float get_deadzone(SDL_GamepadAxis axis) {
    switch (axis) {
        case SDL_GAMEPAD_AXIS_LEFTX:
        case SDL_GAMEPAD_AXIS_LEFTY:
        case SDL_GAMEPAD_AXIS_RIGHTX:
        case SDL_GAMEPAD_AXIS_RIGHTY:
            return 0.06f;

        default:
            return 0.0f;
    }
}

float Gamepad::get_axis(SDL_GamepadAxis axis) const {
    if (axis >= SDL_GAMEPAD_AXIS_COUNT) return 0.0f;
    float deadzone = get_deadzone(axis);
    float value = (float)SDL_GetGamepadAxis(handle, axis) / 32767;
    if (std::abs(value) < deadzone) return 0.0f;
    return (value - std::copysign(deadzone, value)) / (1.0f - deadzone);
}

GamepadManager::GamepadManager() {
    int nr_joysticks = 0;
    SDL_JoystickID* joysticks = SDL_GetGamepads(&nr_joysticks);

    for (int i = 0; i < nr_joysticks; i++) {
        SDL_Gamepad* gamepad = SDL_OpenGamepad(joysticks[i]);
        if (!gamepad) continue;
        gamepads.emplace_back(joysticks[i], gamepad);
    }

    if (!gamepads.empty()) active = 0;

    SDL_free(joysticks);
}

GamepadManager::~GamepadManager() {
    for (const Gamepad& gamepad : gamepads) SDL_CloseGamepad(gamepad.handle);
}

void GamepadManager::handle_event(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_GAMEPAD_ADDED: {
            bool flag = false;
            for (const Gamepad& gamepad : gamepads)
                if (gamepad.id == event.gdevice.which) { 
                    flag = true;
                    break;
                }
            if (flag) break;
            SDL_Gamepad* gamepad = SDL_OpenGamepad(event.gdevice.which);
            if (!gamepad) break;
            gamepads.emplace_back(event.gdevice.which, gamepad);
            if (!active) active = gamepads.size() - 1;
            break;
        }

        case SDL_EVENT_GAMEPAD_REMOVED:
            for (usize i = 0; i < gamepads.size(); i++) {
                if (gamepads[i].id != event.gdevice.which) continue;
                SDL_CloseGamepad(gamepads[i].handle);
                gamepads.erase(gamepads.begin() + i);
                if (active && *active == i) active = gamepads.empty() ? std::nullopt : std::optional<usize>(0);
                if (active && *active > i) active = --(*active);
                break;
            }
            break;
    }
}

const Gamepad* GamepadManager::get_active() {
    if (!active || *active >= gamepads.size()) return nullptr;
    return &gamepads[*active];
}