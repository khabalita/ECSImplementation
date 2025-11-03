#include <ECS/man/entitymanager.hpp>
#include <Game/sys/render.hpp>
#include <Game/sys/physics.hpp>
#include <raylib.h>

//Constructor
template <typename GameCTX_t>
RenderSystem_t<GameCTX_t>::RenderSystem_t(uint32_t width, uint32_t height)
    :m_width(width), m_height(height)
{
    InitWindow(width, height, "window");
    SetTargetFPS(60);
}

//Destructor
template <typename GameCTX_t>
RenderSystem_t<GameCTX_t>::~RenderSystem_t(){
    CloseWindow();
}
template <typename GameCTX_t>
bool 
RenderSystem_t<GameCTX_t>::update(const GameCTX_t& g) const { // Update se esta ejecutando
    beginFrame();
    drawAllEntities(g);
    endFrame();
    return !WindowShouldClose();
}

template <typename GameCTX_t>
void
RenderSystem_t<GameCTX_t>::beginFrame() const {
    BeginDrawing();
    ClearBackground(WHITE);
}

template <typename GameCTX_t>
void
RenderSystem_t<GameCTX_t>::endFrame() const {
    EndDrawing();
}

template <typename GameCTX_t>
void
RenderSystem_t<GameCTX_t>::drawAllEntities(const GameCTX_t& g) const {
    for (const auto& entity : g.getEntities()) {
        const auto* pos = entity.template getComponent<PositionComponent_t>();
        const auto* ren = entity.template getComponent<RenderComponent_t>();

        if (pos && ren) {
            drawEntity(*ren, *pos);
        }
    }
}

template <typename GameCTX_t>
void
RenderSystem_t<GameCTX_t>::drawEntity( const RenderComponent_t& ren, const PositionComponent_t& pos) const {
 
    if (ren.texture && ren.texture->id !=0) {
        DrawTextureEx(
            *ren.texture,
            { pos.posX, pos.posY },
            0.0f,
            1.0f,
            WHITE
        );
    }
}