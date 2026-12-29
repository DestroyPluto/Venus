#pragma once
#include <memory>
#include <vector>
#include "Keyboard.h"
#include "TimeManager.h"
#include "Mouse.h"
#include "Entity.h"

namespace engine {
    class Scene {
    public:
        Scene(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse);
        virtual void update();
        std::vector<Entity*> getEntities() { return m_Entities; }
        bool isPaused() const { return m_isPaused; }
        void setPaused(bool paused) { m_isPaused = paused; }
        bool shouldExit() const { return m_shouldExit; }
        virtual ~Scene() = default;
    protected:
        bool m_shouldExit = false;
        std::vector<Entity*> m_Entities;
        std::shared_ptr<Keyboard> m_keyboard;
        std::shared_ptr<TimeManager> m_timeManager;
        std::shared_ptr<Mouse> m_mouse;
    private:

        bool m_isPaused = false;

        void updateEntity(Entity* entity, EntityContext context);
    };

}