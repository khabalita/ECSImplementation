#pragma once
#include <ECS/man/entitymanager.hpp>
#include <ECS/man/componentstorage.hpp>
#include <ECS/man/resourcemanager.hpp>
#include <Game/cmp/render.hpp>
#include <Game/cmp/physics.hpp>
#include <Game/cmp/collider.hpp>
#include <Game/cmp/input.hpp>

struct GameObjectFactory_t {
    GameObjectFactory_t(ECS::EntityManager_t& em,
                        ECS::ComponentStorage_t& cs,
                        ECS::ResourceManager_t& res)
        : m_EntMan(em), m_ComStore(cs), m_ResMan(res)
    {}

    ECS::Entity_t& createEntity(uint32_t x, uint32_t y,
                                std::string_view texturePath,
                                std::string_view jsonKey) const;

    ECS::Entity_t& createPlayer(uint32_t x, uint32_t y) const;

    template<typename CALLABLE_t>
    ECS::Entity_t& createSpawner(uint32_t x, uint32_t y, CALLABLE_t callback) const;

private:
    ECS::EntityManager_t& m_EntMan;
    ECS::ComponentStorage_t& m_ComStore;
    ECS::ResourceManager_t& m_ResMan;
};

