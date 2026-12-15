#pragma once
#include <cstdint>
#include <glm/glm.hpp>

namespace rendering{

    typedef enum entityType : uint8_t {
        ENTITY_TYPE_SPRITE_WORLD,
        ENTITY_TYPE_SPRITE_SCREEN,
        ENTITY_TYPE_TEXT
    } EntityType;

    typedef struct Transform {
        glm::vec3 position;
        glm::vec3 rotation;
        glm::vec3 scale;
    } Transform;

    typedef struct RenderingEntity {
        uint32_t id;
        EntityType type;
        glm::vec4 baseColour;
        Transform transform;
        const char* data; //either a texture path or text string depending on the entity type.
    } RenderingEntity;

}