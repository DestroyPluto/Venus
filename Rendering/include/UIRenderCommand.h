#pragma once
#include "RenderCommand.h"

namespace rendering {
    class UIRenderCommand : public RenderCommand {
    public:
        UIRenderCommand(const UIEntity& entity, glm::vec4 uiAnchors, std::weak_ptr<Shader> shader);
        virtual void update(const RenderingEntity& entity) override;
        void updateAnchor(const glm::vec4 uiAnchors) override;
    protected:
        void updateModelMatrix();
        glm::vec3 m_position;
        glm::vec3 m_rotation;
        glm::vec3 m_scale;
        glm::vec2 m_offset;
        UIAnchor m_anchor;

    private:
    };
}