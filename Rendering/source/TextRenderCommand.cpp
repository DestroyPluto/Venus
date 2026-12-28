#include "TextRenderCommand.h"
#include <glad/glad.h>
#include <string_view>

using namespace rendering;

TextRenderCommand::TextRenderCommand(const TextEntity& entity, glm::vec4 uiAnchours, std::weak_ptr<Shader> shader,
                                    std::weak_ptr<FontMap> fontMap)
    : UIRenderCommand(entity, uiAnchours, shader), m_text(entity.text), m_fontMap(fontMap)
    {

    //create the VAO/VBO used for rendering the glyphs
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
}

void TextRenderCommand::update(const RenderingEntity& entity) {
    UIRenderCommand::update(entity);
    m_text = static_cast<const TextEntity&>(entity).text;
}

void TextRenderCommand::execute() {
    m_shader.lock()->Bind();
    m_shader.lock()->setUniform("colour", m_vertexColour);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(m_VAO);

    if (m_text.empty() || !m_fontMap.lock()) {
        return;
    }

    float x = m_position.x + m_offset.x;
    float y = m_position.y + m_offset.y;

    for (char c : std::string_view(m_text)) {
        const Character* ch = m_fontMap.lock()->getCharacter(c);

        float xpos = x + ch->Bearing.x;
        float ypos = y - (ch->Size.y - ch->Bearing.y);

        float w = ch->Size.x;
        float h = ch->Size.y;

        float vertices[6][4] = {
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch->TextureID);

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        x += (ch->Advance >> 6); // Bitshift by 6 to get value in pixels (2^6 = 64)
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);

    glDisable(GL_BLEND); //reset state
    
}