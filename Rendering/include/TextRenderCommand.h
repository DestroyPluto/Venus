#pragma once
#include "UIRenderCommand.h"
#include "FontMap.h"

namespace rendering {

    class TextRenderCommand : public UIRenderCommand {
    public:
        TextRenderCommand(const TextEntity& entity, glm::vec4 uiAnchours, std::weak_ptr<Shader> shader, std::weak_ptr<FontMap> fontMap);
        void update(const RenderingEntity& entity) override;
        void execute() override;
    private:
        const char* m_text;
        uint32_t m_VBO;
        uint32_t m_VAO;
        std::weak_ptr<FontMap> m_fontMap;
        glm::vec3 m_colour;
    };
}