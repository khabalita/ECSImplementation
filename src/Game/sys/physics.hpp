#pragma once
#include <ECS/util/typealiases.hpp>
#include <Game/util/gamecontext.hpp>

struct PhysicsSystem_t {
    //al hacer un constructor por default no hace falta declarar un destructor
    explicit PhysicsSystem_t() = default;

    void update(GameContext_t& cmp, float delta) const;
    
};



