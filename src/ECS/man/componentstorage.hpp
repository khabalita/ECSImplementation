// componentstorage.hpp (fragmento)
#pragma once
#include <ECS/man/sparseset.hpp>
#include <ECS/util/typealiases.hpp>
#include <unordered_map>
#include <memory>

namespace ECS {

struct IComponentContainer { virtual ~IComponentContainer() = default; };

template<typename CMP_t>
struct ComponentContainer : IComponentContainer {
    SparseSet<CMP_t> set;
};

struct ComponentStorage_t {

    template<typename CMP_t, typename... Args>
    CMP_t& createComponent(uint32_t entityId, Args&&... args){
        auto id = CMP_t::getComponentTypeID();
        ensureContainer<CMP_t>(id);
        auto* cont = static_cast<ComponentContainer<CMP_t>*>(m_containers[id].get());
        return cont->set.emplace(entityId, CMP_t{entityId, std::forward<Args>(args)...});
    }

    template<typename CMP_t>
    CMP_t* getForEntity(uint32_t entityId){
        auto id = CMP_t::getComponentTypeID();
        auto it = m_containers.find(id);
        if(it == m_containers.end()) return nullptr;
        auto* cont = static_cast<ComponentContainer<CMP_t>*>(it->second.get());
        return cont->set.get(entityId);
    }

    template<typename CMP_t>
    bool has(uint32_t entityId) const {
        auto id = CMP_t::getComponentTypeID();
        auto it = m_containers.find(id);
        if(it == m_containers.end()) return false;
        auto* cont = static_cast<ComponentContainer<CMP_t>*>(it->second.get());
        return cont->set.has(entityId);
    }

    template<typename CMP_t>
    void remove(uint32_t entityId){
        auto id = CMP_t::getComponentTypeID();
        auto it = m_containers.find(id);
        if(it==m_containers.end()) return;
        auto* cont = static_cast<ComponentContainer<CMP_t>*>(it->second.get());
        cont->set.remove(entityId);
    }

    template<typename CMP_t>
    ComponentContainer<CMP_t>& getContainer() {
        auto typeId = CMP_t::getComponentTypeID();
        ensureContainer<CMP_t>(typeId);
        return *static_cast<ComponentContainer<CMP_t>*>(m_containers[typeId].get());
    }

    Hash_t<ComponentTypeID_t, std::unique_ptr<IComponentContainer>> m_containers;

private:
    template<typename CMP_t>
    void ensureContainer(ComponentTypeID_t id){
        if(m_containers.find(id) == m_containers.end()){
            m_containers[id] = std::make_unique<ComponentContainer<CMP_t>>();
        }
    }
};

}