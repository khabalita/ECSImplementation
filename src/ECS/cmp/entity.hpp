// entity.hpp
#pragma once
#include <bitset>
#include <cstdint>

namespace ECS {
constexpr size_t MAX_COMPONENTS = 256;

struct Entity_t {
    uint32_t id{0};
    std::bitset<MAX_COMPONENTS> signature;

    constexpr uint32_t getEntityID() const noexcept { return id; }
};

}
