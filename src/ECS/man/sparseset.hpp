// ecs_sparse_set.hpp
#pragma once
#include <vector>
#include <optional>
#include <cstdint>
#include <cassert>
#include <ECS/util/typealiases.hpp>

namespace ECS {

template<typename T>
struct SparseSet {
    
    void ensureCapacity(uint32_t entityId){
        if(entityId >= sparse.size()) sparse.resize(entityId + 1, size_t(-1));
    }

    bool has(uint32_t entityId) const {
        return entityId < sparse.size() && sparse[entityId] != size_t(-1) &&
               sparse[entityId] < dense.size() && dense[sparse[entityId]] == entityId;
    }

    T& emplace(uint32_t entityId, T&& value){
        ensureCapacity(entityId);
        if(has(entityId)) return values[sparse[entityId]];
        size_t idx = values.size();
        sparse[entityId] = idx;
        dense.push_back(entityId);
        values.push_back(std::move(value));
        return values.back();
    }

    T& emplace(uint32_t entityId, const T& value){
        ensureCapacity(entityId);
        if(has(entityId)) return values[sparse[entityId]];
        size_t idx = values.size();
        sparse[entityId] = idx;
        dense.push_back(entityId);
        values.push_back(value);
        return values.back();
    }

    void remove(uint32_t entityId){
        if(!has(entityId)) return;
        size_t idx = sparse[entityId];
        size_t last = values.size() - 1;
        if(idx != last){
            values[idx]  = std::move(values[last]);
            dense[idx]   = dense[last];
            sparse[dense[idx]] = idx;
        }
        values.pop_back();
        dense.pop_back();
        sparse[entityId] = size_t(-1);
    }

    T* get(uint32_t entityId){
        if(!has(entityId)) return nullptr;
        return &values[sparse[entityId]];
    }

    const T* get(uint32_t entityId) const {
        if(!has(entityId)) return nullptr;
        return &values[sparse[entityId]];
    }

    // sparse: entity id -> dense index (size = max_id+1)
    Vec_t<size_t> sparse;
    Vec_t<uint32_t> dense;      // entity ids
    Vec_t<T>       values;      // parallel to dense
};

}