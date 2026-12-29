#pragma once
#include <memory>
#include <vector>
#include "Keyboard.h"
#include "TimeManager.h"
#include "Mouse.h"
#include "Entity.h"
#include "Player.h"
#include "Menu.h"

namespace engine {
    class Engine;

    typedef struct sceneContext {
        Engine* engine;
        EntityContext entityContext;
    }SceneContext;

    constexpr static const char* SCENE_TITLE_SCREEN = "TitleScreen";
    constexpr static const char* SCENE_SCENE_ONE = "SceneOne";

    class Scene {
    public:
        Scene(SceneContext context);
        virtual void update();
        std::vector<Entity*> getEntities() { return m_Entities; }
        bool isPaused() const { return m_isPaused; }
        void setPaused(bool paused) { m_isPaused = paused; }
        bool shouldExit() const { return m_shouldExit; }

        virtual ~Scene() = default;

    protected:
        bool m_shouldExit = false;
        std::vector<Entity*> m_Entities;
        std::vector<UIEntity*> m_UIEntities;
        std::shared_ptr<Keyboard> m_keyboard;
        std::shared_ptr<TimeManager> m_timeManager;
        std::shared_ptr<Mouse> m_mouse;

        Engine* m_engine;

        void changeScene(const char* sceneName);
        void addUIEntity(UIEntity* uiEntity);

     //   virtual void saveState();
     //   virtual void loadState();

    private:

        bool m_isPaused = false;

        void updateEntity(Entity* entity, EntityContext context);

        
    };

}