#include "UIRenderCommand.h"
#include <glm/gtc/matrix_transform.hpp>


using namespace rendering;

UIRenderCommand::UIRenderCommand(const UIEntity& entity, glm::vec4 uiAnchours, std::weak_ptr<Shader> shader)
    : RenderCommand(entity, shader) {
    m_anchor = entity.anchor;
    m_offset = glm::vec2(0.0f, 0.0f);
    updateAnchor(uiAnchours);
    update(entity);
}

void UIRenderCommand::update(const RenderingEntity& entity) {
    
    m_position = entity.transform.position;
    m_position.z = clampToLayer(m_position.z, entity.type);

    m_rotation = entity.transform.rotation;
    m_scale = entity.transform.scale;
    
    m_rotation = entity.transform.rotation;
    m_scale = entity.transform.scale;

    updateModelMatrix();

    m_vertexColour = entity.baseColour;

    m_isActive = entity.isActive;
}

void UIRenderCommand::updateAnchor(glm::vec4 uiAnchors) {
    switch (m_anchor) {
    case UI_ANCHOR_TOP:
        m_offset.y = uiAnchors.y - m_scale.y * 0.5f;
        break;
    case UI_ANCHOR_BOTTOM:
        m_offset.y = uiAnchors.w + m_scale.y * 0.5f;
        break;
    case UI_ANCHOR_LEFT:
        m_offset.x = uiAnchors.x + m_scale.x * 0.5f;
        break;
    case UI_ANCHOR_RIGHT:
        m_offset.x = uiAnchors.z - m_scale.x * 0.5f;
        break;
    case UI_ANCHOR_CENTER:
    default:
        break;
    }

    updateModelMatrix();
}

void UIRenderCommand::updateModelMatrix(){
    m_modelMatrix = glm::mat4(1.0f);
    m_modelMatrix = glm::translate(m_modelMatrix, m_position + glm::vec3(m_offset, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(m_rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(m_rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(m_rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m_modelMatrix = glm::scale(m_modelMatrix, m_scale);

}

