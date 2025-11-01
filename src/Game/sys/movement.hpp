#pragma once
#include <Game/cmp/input.hpp>
#include <Game/cmp/physics.hpp>
#include <ECS/util/typealiases.hpp>
#include <Game/util/gamecontext.hpp>

struct MovementSystem_t{
    explicit MovementSystem_t() = default;

    void update(GameContext_t& cmp, float delta) const;
};