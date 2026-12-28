#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include "Keyboard.h"
#include "TimeManager.h"
#include "EngineStructs.h"
#include "GUID.h"
#include <vector>

namespace engine {
    class Entity {
    public:
        Entity();

        virtual void update(EntityContext dep) {};

        //getters and setters
        GUID& getId() { return m_id; }
        glm::vec3 getPosition() const { return m_position; }
        glm::vec3 getRotation() const { return m_rotation; }
        glm::vec3 getScale() const { return m_scale; }
        glm::vec4 getColour() const { return m_colour; }
        bool isDirty() const { return m_dirty; }
        void setDirty(bool dirty) { m_dirty = dirty; }

        bool isUIEntity() const { return m_isUIEntity; }
        const std::vector<Entity*>& getChildren() const { return m_children; }
        void addChild(Entity* child) { m_children.push_back(child); }

    protected:
        glm::vec3 m_position;
        glm::vec3 m_rotation;
        glm::vec3 m_scale;

        glm::vec4 m_colour;
        bool m_isUIEntity = false; //default to false, only UIEntity will set this to true.
    private:
        GUID m_id;
        bool m_dirty;
        std::vector<Entity*> m_children;
    };
}