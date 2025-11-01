#pragma once
#include <ECS/util/keyboard.hpp>
#include <Game/cmp/input.hpp>
#include <Game/util/gamecontext.hpp>

struct InputSystem_t {
    //Constructor explicito
    explicit InputSystem_t(ECS::Keyboard_t& kb)
        : keyboard(kb)
    {}

    void update(GameContext_t& cmp) const;

private:
    ECS::Keyboard_t& keyboard;
};