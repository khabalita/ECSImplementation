#include <Game/sys/movement.hpp>
#include <Game/cmp/physics.hpp>
#include <Game/cmp/input.hpp>

template <typename GameCTX_t>
void MovementSystem_t<GameCTX_t>::update(GameCTX_t& g) const {
    const float MOVE_FORCE = 200.0f;
    const float JUMP_FORCE = -350.0f;

    for (auto& entity : g.getEntities()) {
        auto* input = entity.template getComponent<InputComponent_t>();
        auto* phy = entity.template getComponent<PhysicsComponent_t>();

        if(!input || !phy) continue;

        float fX = 0.0f;
        float fY = 0.0f;

        if (input->moveRight) fX += MOVE_FORCE;
        if (input->moveLeft)  fX -= MOVE_FORCE;

        // Aplica el impulso del salto
        if (input->jump && phy->onFloor) {
            phy->velY = JUMP_FORCE;
            phy->onFloor = false;
        }

        phy->accX += fX;
        phy->accY += fY;
    }
}