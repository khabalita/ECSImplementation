#pragma once
#include <cstdint>
#include <ECS/cmp/component.hpp>

// patron Curiously Recurring Template Patter (CRTP)
struct PositionComponent_t : public ECS::ComponentBase_t<PositionComponent_t>{
    //evita que se produzcan conversiones de tipo implicitas
    explicit PositionComponent_t(ECS::EntityID_t eid) 
        : ComponentBase_t(eid)
    {};
    
    float posX { 0.0f };
    float posY { 0.0f };
};