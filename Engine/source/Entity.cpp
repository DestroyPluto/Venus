#include "Entity.h"

using namespace engine;

Entity::Entity() {
    m_id = GUID();
    m_position = glm::vec3(0.0f, 0.0f, 0.0f);
    m_rotation = glm::vec3(0.0f, 0.0f, 0.0f);
    m_scale = glm::vec3(1.0f, 1.0f, 1.0f);

    m_colour = glm::vec4(0.0f, 0.5f, 0.5f, 1.0f);
    m_dirty = true; //always start off dirty so that the rendering engine will create it on the first frame.
    m_children = std::vector<Entity*>();
}

glm::vec3 Entity::getPosition() const {

    if(m_parent)
        return m_parent->getPosition() + m_position;
    return m_position;
}

glm::vec3 Entity::getRotation() const {
    if (m_parent)
        return m_parent->getRotation() + m_rotation;
    return m_rotation;
}

glm::vec3 Entity::getScale() const {
    if (m_parent)
        return m_parent->getScale() * m_scale;
    return m_scale;
}


void Entity::setDirty(bool dirty) {
    m_dirty = dirty;
    if(m_parent && m_parent->isDirty() != dirty)
        m_parent->setDirty(dirty);
    for (Entity* child : m_children) {
        if (child->isDirty() != dirty)
            child->setDirty(dirty);
    }
}

void Entity::addChild(Entity* child) {
    m_children.push_back(child);
    child->m_parent = this;
    setDirty(true); //mark this entity as dirty since it has a new child.
}

void Entity::setActive(bool active) {
    m_isActive = active;
    if (m_parent && m_parent->isActive() != active)
        m_parent->setActive(active);

    for (Entity* child : m_children) {
        if (child->isActive() != active)
            child->setActive(active);
    }
    setDirty(true);
}