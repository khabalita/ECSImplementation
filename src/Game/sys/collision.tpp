#include <Game/sys/collision.hpp>
#include <Game/cmp/physics.hpp>
#include <Game/cmp/collider.hpp>
#include <Game/cmp/position.hpp>

template <typename GameCTX_t>
CollisionSystem_t<GameCTX_t>::CollisionSystem_t(uint32_t w, uint32_t h)
    : m_w(w), m_h(h)
{}

template <typename GameCTX_t>
bool
CollisionSystem_t<GameCTX_t>::update(GameCTX_t& g) const {
    for (auto& entity : g.getEntities()) {
        auto* col = entity.template getComponent<ColliderComponent_t>();
        auto* phy = entity.template getComponent<PhysicsComponent_t>();
        auto* pos = entity.template getComponent<PositionComponent_t>();

        if(!col || !phy || !pos) continue;

        // Convierte las coordenadas de sprites en coordenadas de pantalla
        auto xL { pos->posX + col->xLeft  }; //xL --> xLeft
        auto xR { pos->posX + col->xRight }; //xR --> xRight
        auto yU { pos->posY + col->yUp    }; //yU --> yUp
        auto yD { pos->posY + col->yDown  }; //yD --> yDown

        if (xL < 0) {
            // Reajusta posX para que el borde izquierdo (xL) quede exactamente en 0
            pos->posX -= xL; 
            phy->velX = 0;
        }

        if (xR > m_w) {
            // Reajusta posX para que el borde derecho (xR) quede exactamente en m_w
            pos->posX -= (xR - m_w);
            phy->velX = 0;
        }

        if (yU < 0) {
            pos->posY -= yU;
            phy->velY = 0;
        }

        if (yD >= m_h) {
            pos->posY -= (yD - m_h);
            phy->velY = 0;
            phy->onFloor = true;
        }
    }
    return true;
}

