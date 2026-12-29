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
        glm::vec3 getPosition() const;
        glm::vec3 getRotation() const;
        glm::vec3 getScale() const;
        glm::vec4 getColour() const { return m_colour; }
        void setPosition(const glm::vec3& position) { m_position = position; setDirty(true); }
        void setRotation(const glm::vec3& rotation) { m_rotation = rotation; setDirty(true); }
        void setScale(const glm::vec3& scale) { m_scale = scale; setDirty(true); }
        void setColour(const glm::vec4& colour) { m_colour = colour; setDirty(true); }
        bool isDirty() const { return m_dirty; }
        void setDirty(bool dirty);

        bool isUIEntity() const { return m_isUIEntity; }
        const std::vector<Entity*>& getChildren() const { return m_children; }
        void addChild(Entity* child);
        void setActive(bool active);
        bool isActive() const { return m_isActive; }
       
    protected:
        glm::vec3 m_position;
        glm::vec3 m_rotation;
        glm::vec3 m_scale;

        glm::vec4 m_colour;
        bool m_isUIEntity = false; //default to false, only UIEntity will set this to true.
        bool m_isActive = true;
        std::vector<Entity*> m_children;
    private:
        GUID m_id;
        bool m_dirty;
        Entity* m_parent = nullptr;
    };
}