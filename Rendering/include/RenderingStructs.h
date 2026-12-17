#pragma once
#include <cstdint>
#include <glm/glm.hpp>

namespace rendering{

    typedef enum entityType : uint8_t {
        ENTITY_TYPE_BACKGROUND,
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


    typedef struct TextEntity : public RenderingEntity {
        const char* fontPath;
        float fontSize;
    } TextEntity;


    //rendering layers and thier min z values.
    static constexpr float RENDER_LAYER_MIN = -1.0f;
    
    static constexpr float RENDER_LAYER_BACKGROUND = 0.0f;
    static constexpr float RENDER_LAYER_WORLD = 10.0f;
    static constexpr float RENDER_LAYER_SCREEN = 20.0f;
    static constexpr float RENDER_LAYER_TEXT = 30.0f;

    static constexpr float RENDER_LAYER_MAX = 40.0f;
    
}