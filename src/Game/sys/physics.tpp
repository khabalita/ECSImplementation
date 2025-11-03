#include <Game/cmp/physics.hpp>
#include <Game/cmp/position.hpp>

template <typename GameCTX_t>
void 
PhysicsSystem_t<GameCTX_t>::update(GameCTX_t& g, float delta) const {
    const float GRAVITY = 400.0f;

    for (auto& entity: g.getEntities()) {
        auto* phy = entity.template getComponent<PhysicsComponent_t>();
        auto* pos = entity.template getComponent<PositionComponent_t>();

        if(!phy || !pos) continue;

        // Reset aceleración antes de acumular fuerzas externas
        float ax = phy->accX;
        float ay = phy->accY;

        // Aplicar gravedad
        if (phy->affectedByGravity)
            ay += GRAVITY;

        // Aplicar fricción
        phy->velX *= (1.0f - phy->friction * delta);
        phy->velY *= (1.0f - phy->friction * delta);

        // Integración de movimiento (Euler)
        phy->velX += (ax / phy->mass) * delta;
        phy->velY += (ay / phy->mass) * delta;

        pos->posX += phy->velX * delta;
        pos->posY += phy->velY * delta;

        phy->clearForces();
    }
}