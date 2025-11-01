#pragma once
#include <vector>
#include <unordered_map>

namespace ECS {

template<typename T>
using Vec_t = std::vector<T>;
template<typename KEY_t, typename VALUE_T>
using Hash_t = std::unordered_map<KEY_t, VALUE_T>;

using EntityID_t        = uint32_t;
using ComponentID_t     = uint32_t;
using ComponentTypeID_t = uint32_t;

} //namespace ECS