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

    typedef enum UIAnchor : uint8_t {
        UI_ANCHOR_TOP,
        UI_ANCHOR_BOTTOM,
        UI_ANCHOR_LEFT,
        UI_ANCHOR_RIGHT,
        UI_ANCHOR_CENTER
    } UIAnchor;

    typedef struct Transform {
        glm::vec3 position;
        glm::vec3 rotation;
        glm::vec3 scale;
    } Transform;

    typedef struct RenderingEntity {
        uint64_t id;
        EntityType type;
        glm::vec4 baseColour;
        Transform transform;
        bool isActive = true;
    } RenderingEntity;

    typedef struct fontType {
        const char* key;
        const char* fontPath;
        float fontSize;
    } FontType;

    typedef struct UIEntity : public RenderingEntity {
        UIAnchor anchor;
    } UIEntity;

    typedef struct TextEntity : public UIEntity {
        FontType font;
        std::string text;
    } TextEntity;

    typedef std::variant<RenderingEntity, TextEntity, UIEntity> DirtyEntity;

    //rendering layers and thier min z values.
    static constexpr float RENDER_LAYER_MIN = -1.0f;
    
    static constexpr float RENDER_LAYER_BACKGROUND = 0.0f;
    static constexpr float RENDER_LAYER_WORLD = 10.0f;
    static constexpr float RENDER_LAYER_SCREEN = 20.0f;
    static constexpr float RENDER_LAYER_TEXT = 30.0f;

    static constexpr float RENDER_LAYER_MAX = 40.0f;

    //variable space fonts
    static constexpr FontType FONT_MERRIWEATHER_24 = { "Merriweather_24","Fonts/Merriweather_120pt-Regular.ttf", 24.0f };
    static constexpr FontType FONT_MERRIWEATHER_BOLD_24 = { "Merriweather_Bold_24","Fonts/Merriweather_120pt-Bold.ttf", 24.0f };
    static constexpr FontType FONT_MERRIWEATHER_ITALIC_24 = { "Merriweather_Italic_24","Fonts/Merriweather_120pt-Italic.ttf", 24.0f };
    static constexpr FontType FONT_MERRIWEATHER_BOLD_ITALIC_24 = { "Merriweather_Bold_Italic_24","Fonts/Merriweather_120pt-BoldItalic.ttf", 24.0f };

    static constexpr FontType FONT_MERRIWEATHER_48 = { "Merriweather_48","Fonts/Merriweather_120pt-Regular.ttf", 48.0f };
    static constexpr FontType FONT_MERRIWEATHER_BOLD_48 = { "Merriweather_Bold_48","Fonts/Merriweather_120pt-Bold.ttf", 48.0f };
    static constexpr FontType FONT_MERRIWEATHER_ITALIC_48 = { "Merriweather_Italic_48","Fonts/Merriweather_120pt-Italic.ttf", 48.0f };
    static constexpr FontType FONT_MERRIWEATHER_BOLD_ITALIC_48 = { "Merriweather_Bold_Italic_48","Fonts/Merriweather_120pt-BoldItalic.ttf", 48.0f };


    //monospace fonts
    static constexpr FontType FONT_IBM_PLEX_MONO_24 = { "IBM-PLEX-MONO_24", "Fonts/IBMPlexMono-regular.ttf", 24.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_BOLD_24 = { "IBM-PLEX-MONO_Bold_24", "Fonts/IBMPlexMono-Bold.ttf", 24.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_ITALIC_24 = { "IBM-PLEX-MONO_Italic_24", "Fonts/IBMPlexMono-Italic.ttf", 24.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_BOLD_ITALIC_24 = { "IBM-PLEX-MONO_Bold_Italic_24", "Fonts/IBMPlexMono-BoldItalic.ttf", 24.0f };

    static constexpr FontType FONT_IBM_PLEX_MONO_48 = { "IBM-PLEX-MONO_48", "Fonts/IBMPlexMono-regular.ttf", 48.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_BOLD_48 = { "IBM-PLEX-MONO_Bold_48", "Fonts/IBMPlexMono-Bold.ttf", 48.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_ITALIC_48 = { "IBM-PLEX-MONO_Italic_48", "Fonts/IBMPlexMono-Italic.ttf", 48.0f };
    static constexpr FontType FONT_IBM_PLEX_MONO_BOLD_ITALIC_48 = { "IBM-PLEX-MONO_Bold_Italic_48", "Fonts/IBMPlexMono-BoldItalic.ttf", 48.0f };

    static constexpr FontType FONT_DEFAULT = FONT_MERRIWEATHER_24;
}