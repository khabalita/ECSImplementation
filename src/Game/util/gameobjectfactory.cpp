#include <Game/util/gameobjectfactory.hpp>
#include <Game/data/metadata.hpp>
#include <ECS/man/resourcemanager.hpp>

#include <iostream>

extern ColliderMetadataMap metadata_map;

ECS::Entity_t&
GameObjectFactory_t::createEntity(uint32_t x, uint32_t y,
                                  std::string_view texturePath,
                                  std::string_view jsonKey) const
{
    using namespace ECS;

    Entity_t& entity = m_EntMan.createEntity();
    EntityID_t eid = entity.id;

    // COMPONENTE RENDER
    auto& ren = m_ComStore.createComponent<RenderComponent_t>(eid, m_ResMan, std::string(texturePath));
    entity.signature.set(RenderComponent_t::getComponentTypeID());

    ren.w = ren.texture->width;
    ren.h = ren.texture->height;

    // COMPONENTE PHYSICS
    auto& phy = m_ComStore.createComponent<PhysicsComponent_t>(eid);
    phy.posX = x; phy.posY = y;
    entity.signature.set(PhysicsComponent_t::getComponentTypeID());

    // COMPONENTE COLLIDER
    auto& col = m_ComStore.createComponent<ColliderComponent_t>(eid);
    entity.signature.set(ColliderComponent_t::getComponentTypeID());

    if (metadata_map.count(std::string(jsonKey))) {
        const auto& bounds = metadata_map.at(std::string(jsonKey));
        col.xLeft = bounds.xLeft;
        col.xRight = bounds.xRight;
        col.yUp = bounds.yUp;
        col.yDown = bounds.yDown;
        std::cout << "[Factory] Collider ajustado para: " << jsonKey << "\n";
    } else {
        col.xLeft = 0;
        col.xRight = ren.w;
        col.yUp = 0;
        col.yDown = ren.h;
        std::cerr << "[Factory] ADVERTENCIA: sin metadatos para " << jsonKey
                  << ". Usando bounding box completo.\n";
    }

    std::cout << "[Factory] Entidad creada (" << x << "," << y
              << ") textura=" << texturePath << "\n";
    return entity;
}


ECS::Entity_t&
GameObjectFactory_t::createPlayer(uint32_t x, uint32_t y) const {
    using namespace ECS;
    const std::string path = "assets/texture/Player.png";
    const std::string jsonKey = "Player";

    Entity_t& e = createEntity(x, y, path, jsonKey);
    EntityID_t id = e.id;

    // INPUT COMPONENT
    auto& input = m_ComStore.createComponent<InputComponent_t>(id);
    e.signature.set(InputComponent_t::getComponentTypeID());

    return e;
}
