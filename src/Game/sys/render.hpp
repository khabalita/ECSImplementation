#pragma once
#include <cstdint>
#include <memory>
#include <ECS/util/typealiases.hpp>
#include <Game/util/gamecontext.hpp>

//struct EntityManager_t;
struct RenderComponent_t;
struct PhysicsComponent_t;

struct RenderSystem_t {
    explicit RenderSystem_t(uint32_t width, uint32_t height);
    ~RenderSystem_t();

    bool update(const GameContext_t& cmp) const;
    void beginFrame() const;
    void endFrame() const;
    void drawAllEntities(const GameContext_t& cmp) const;
    void drawEntity(const RenderComponent_t& ren, const PhysicsComponent_t& phy) const;

private:
    uint32_t m_width;
    uint32_t m_height;
};