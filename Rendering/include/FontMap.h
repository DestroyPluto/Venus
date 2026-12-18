#pragma once
#include <cstdint>
#include <glm/mat4x4.hpp>
#include <map>
#include "RenderingStructs.h"

namespace rendering {

    struct Character {
        uint32_t TextureID;   // ID handle of the glyph texture
        glm::ivec2 Size;    // Size of glyph
        glm::ivec2 Bearing;  // Offset from baseline to left/top of glyph
        uint32_t Advance;    // Offset to advance to next glyph
    };
    class FontMap {
    public:
        FontMap(FontType font);
        const Character* getCharacter(char c);

    private:
        std::map<char, Character> m_characters;
        const char* m_fontPath;
        const uint32_t m_fontSize; // Default font size
    };
}