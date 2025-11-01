// entitymanager.hpp (relevante)
#pragma once
#include <vector>
#include <optional>
#include <cassert>
#include <ECS/cmp/entity.hpp>
#include <ECS/util/typealiases.hpp>

namespace ECS {

constexpr uint32_t NumInitialEntities { 200 };

struct EntityManager_t {
    explicit EntityManager_t(){
        m_entities_by_id.resize(NumInitialEntities + 1);
        nextID = 1;
    }

    Entity_t& createEntity(){
        uint32_t id = nextID++;
        if(id >= m_entities_by_id.size()) m_entities_by_id.resize(id * 2);
        m_entities_by_id[id].emplace();
        m_entities_by_id[id]->id = id;
        m_active_entities.push_back(id);
        return *m_entities_by_id[id];
    }

    void destroyEntity(uint32_t id){
        if(id < m_entities_by_id.size() && m_entities_by_id[id].has_value()){
            m_entities_by_id[id].reset();
            // opcional: compactar m_active_entities
        }
    }

    Entity_t* getEntityByID(uint32_t id){
        if(id < m_entities_by_id.size() && m_entities_by_id[id].has_value())
            return &(*m_entities_by_id[id]);
        return nullptr;
    }

private:
    Vec_t<std::optional<Entity_t>> m_entities_by_id;
    Vec_t<uint32_t> m_active_entities;
    uint32_t nextID{1};
};

} //namespace ECS
