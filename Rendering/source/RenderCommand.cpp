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
    glm::vec3 finalPosition = entity.transform.position;

    switch (entity.type) {
    case ENTITY_TYPE_SPRITE_WORLD:
        if (finalPosition.z < RENDER_LAYER_SCREEN) {
            finalPosition.z = RENDER_LAYER_SCREEN + 0.1f; //make sure it is above the screen layer.
        }
        else if (finalPosition.z > RENDER_LAYER_WORLD) {
            finalPosition.z = RENDER_LAYER_WORLD;
        }
        break;
    case ENTITY_TYPE_SPRITE_SCREEN:
        if (finalPosition.z < RENDER_LAYER_TEXT) {
            finalPosition.z = RENDER_LAYER_TEXT + 0.1f;
        }
        else if (finalPosition.z > RENDER_LAYER_SCREEN) {
            finalPosition.z = RENDER_LAYER_SCREEN;
        }
        break;
    case ENTITY_TYPE_BACKGROUND:
        if (finalPosition.z < RENDER_LAYER_BACKGROUND) {
            finalPosition.z = RENDER_LAYER_BACKGROUND + 0.1f;
        }
        else if (finalPosition.z > RENDER_LAYER_MAX) {
            finalPosition.z = RENDER_LAYER_MAX;
        }
        break;
    case ENTITY_TYPE_TEXT:
        if (finalPosition.z < RENDER_LAYER_MIN) {
            finalPosition.z = RENDER_LAYER_MIN + 0.1f;
        }
        else if (finalPosition.z > RENDER_LAYER_TEXT) {
            finalPosition.z = RENDER_LAYER_TEXT;
        }
        break;
    };


    m_modelMatrix = glm::mat4(1.0f);
    m_modelMatrix = glm::translate(m_modelMatrix, finalPosition);
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(entity.transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m_modelMatrix = glm::scale(m_modelMatrix, entity.transform.scale);

    m_vertexColour = entity.baseColour;

}

void RenderCommand::execute() {
    //only render if there is a valid shader to use.
    if (auto shader = m_shader.lock()) {
        shader->Bind();
        shader->setUniform("colour", m_vertexColour);
        shader->setUniform("model", m_modelMatrix);
        m_geometry->drawGeometry();
        shader->Unbind();
    }
}
