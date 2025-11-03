#pragma once
#include <cstdint>
#include <memory>
#include <ECS/util/typealiases.hpp>
#include <Game/cmp/position.hpp> 

//struct EntityManager_t;
struct RenderComponent_t;

template <typename GameCTX_t>
struct RenderSystem_t {
    explicit RenderSystem_t(uint32_t width, uint32_t height);
    ~RenderSystem_t();

    bool update(const GameCTX_t& g) const;
    void beginFrame() const;
    void endFrame() const;
    void drawAllEntities(const GameCTX_t& g) const;
    void drawEntity(const RenderComponent_t& ren, const PositionComponent_t& pos) const;

private:
    uint32_t m_width;
    uint32_t m_height;
};