#pragma once
#include <memory>
#include "Keyboard.h"
#include "TimeManager.h"
#include "Mouse.h"
#include <vector>
#include "Entity.h"
#include "Player.h"
#include "UIEntity.h"
#include "Menu.h"
#include "Scene.h"
#include <unordered_map>

namespace engine {

    class Engine {
    public:

        Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse);
        void update();

        std::vector<Entity*> getEntities();

        bool shouldExit() const { return m_shouldExit; }
        void changeScene(const char* sceneName);

        bool shouldClearScene() const { return m_shouldClearScene; }
        void setShouldClearScene(bool shouldClear) { m_shouldClearScene = shouldClear; }

    private:
        std::shared_ptr<Keyboard> m_keyboard;
        std::shared_ptr<TimeManager> m_timeManager;
        std::shared_ptr<Mouse> m_mouse;

        bool m_shouldExit = false;

        const char* m_currentSceneName;
        std::unordered_map<const char*, std::unique_ptr<Scene>> m_sceneMap;
        bool m_shouldClearScene = false;

        
    };
}