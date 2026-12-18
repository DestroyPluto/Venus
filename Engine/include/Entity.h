#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include  "Keyboard.h"
#include  "TimeManager.h"
#include "EngineStructs.h"


namespace engine {
    class Entity {
    public:
        Entity();

        virtual void update(EntityContext dep) {};

        //getters and setters
        uint32_t getId() const { return m_id; }
        glm::vec3 getPosition() const { return m_position; }
        glm::vec3 getRotation() const { return m_rotation; }
        glm::vec3 getScale() const { return m_scale; }
        glm::vec4 getColour() const { return m_colour; }
        bool isDirty() const { return m_dirty; }
        void setDirty(bool dirty) { m_dirty = dirty; }


    protected:
        glm::vec3 m_position;
        glm::vec3 m_rotation;
        glm::vec3 m_scale;

        glm::vec4 m_colour;
    private:
        uint32_t m_id;
        static uint32_t s_nextId;

        bool m_dirty;
    };
}