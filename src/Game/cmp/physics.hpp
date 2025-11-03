#pragma once
#include <cstdint>
#include <ECS/cmp/component.hpp>

// patron Curiously Recurring Template Patter (CRTP)
struct PhysicsComponent_t : public ECS::ComponentBase_t<PhysicsComponent_t>{
    //evita que se produzcan conversiones de tipo implicitas
    explicit PhysicsComponent_t(ECS::EntityID_t eid) 
        : ComponentBase_t(eid)
    {};
 
    float velX { 0.0f };
    float velY { 0.0f };
    float accX { 0.0f };
    float accY { 0.0f };
    float mass { 1.0f };
    float friction { 1.0f };
    bool affectedByGravity { true };
    bool onFloor { false };
    
    void clearForces() {
        accX = 0.0f; 
        accY = 0.0f;
    }

};
