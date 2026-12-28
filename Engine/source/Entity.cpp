#include "Entity.h"

using namespace engine;

Entity::Entity() {
    m_id = GUID();
    m_position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_rotation = glm::vec3(0.0f, 0.0f, 0.0f);
    m_scale = glm::vec3(1.0f, 1.0f, 1.0f);

    m_colour = glm::vec4(0.0f, 0.5f, 0.5f, 1.0f);
    m_dirty = true; //always start off dirty so that the rendering engine will create it on the first frame.
}

