#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <variant>
#include <string>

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
    } RenderingEntity;

    typedef struct fontType {
        const char* key;
        const char* fontPath;
        float fontSize;
    } FontType;

    typedef struct TextEntity : public RenderingEntity {
        FontType font;
        const char* text;
    } TextEntity;



    typedef std::variant<RenderingEntity, TextEntity> DirtyEntity;

    //rendering layers and thier min z values.
    static constexpr float RENDER_LAYER_MIN = -1.0f;
    
    static constexpr float RENDER_LAYER_BACKGROUND = 0.0f;
    static constexpr float RENDER_LAYER_WORLD = 10.0f;
    static constexpr float RENDER_LAYER_SCREEN = 20.0f;
    static constexpr float RENDER_LAYER_TEXT = 30.0f;

    static constexpr float RENDER_LAYER_MAX = 40.0f;

    static constexpr FontType FONT_ARIAL_48 = { "ARIAL_48","Fonts/arial.ttf", 48.0f };
    static constexpr FontType FONT_ARIAL_24 = { "ARIAL_24","Fonts/arial.ttf", 24.0f };
    static constexpr FontType FONT_DEFAULT = FONT_ARIAL_48;
}