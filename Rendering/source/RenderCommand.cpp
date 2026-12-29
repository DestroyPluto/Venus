#include "RenderCommand.h"
#include "Geometry.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"

using namespace rendering;

RenderCommand::RenderCommand(const RenderingEntity& entity, std::weak_ptr<Shader> shader){
    m_globalID = entity.id;
    
    m_shader = shader;
    //the command owns the geometry.
    m_geometry = std::make_unique<Geometry>(m_globalID);
    //TODO make it so you can pass in any vertex data.
    m_geometry->addAttribute(0, m_DefaultVertexData, 3);
    
    update(entity);

}

void RenderCommand::update(const RenderingEntity& entity) {

    //clamp z to specific range depending on the entity type
    //there is probably a better/more elegant way to do this, but this works for now.
    //this also assumes we are always in ortho mode
    glm::vec3 finalPosition = entity.transform.position;
    finalPosition.z = clampToLayer(finalPosition.z, entity.type);
    
    m_modelMatrix = glm::mat4(1.0f);
    m_modelMatrix = glm::translate(m_modelMatrix, finalPosition);
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m_modelMatrix = glm::scale(m_modelMatrix, entity.transform.scale);

    m_vertexColour = entity.baseColour;
    m_isActive = entity.isActive;
}

float RenderCommand::clampToLayer(float z, EntityType type) {
    switch (type) {
    case ENTITY_TYPE_BACKGROUND:
        return glm::clamp(z, RENDER_LAYER_MIN, RENDER_LAYER_BACKGROUND);
    case ENTITY_TYPE_SPRITE_WORLD:
        return glm::clamp(z, RENDER_LAYER_BACKGROUND, RENDER_LAYER_WORLD);
    case ENTITY_TYPE_SPRITE_SCREEN:
        return glm::clamp(z, RENDER_LAYER_WORLD, RENDER_LAYER_SCREEN);
    case ENTITY_TYPE_TEXT:
        return glm::clamp(z, RENDER_LAYER_SCREEN, RENDER_LAYER_TEXT);
    default:
        return z; // No clamping for unknown types
    }
}

void RenderCommand::execute() {
    //only render if there is a valid shader to use.
    if (!m_isActive) return;
    
    if (auto shader = m_shader.lock()) {
        shader->Bind();
        shader->setUniform("colour", m_vertexColour);
        shader->setUniform("model", m_modelMatrix);
        m_geometry->drawGeometry();
        shader->Unbind();
    }
}
