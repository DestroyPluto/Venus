#include "engine.h"
#include "TitleScreen.h"
#include "SceneOne.h"

using namespace engine;

Engine::Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse)
    : m_keyboard(keyboard)
    , m_timeManager(timeManager)
    , m_mouse(mouse)
    {

    SceneContext sceneContext{this,{ keyboard, timeManager, mouse } };

    m_sceneMap.emplace(SCENE_TITLE_SCREEN, std::make_unique<TitleScreen>(sceneContext));
    m_sceneMap.emplace(SCENE_SCENE_ONE, std::make_unique<SceneOne>(sceneContext));

    m_currentSceneName = SCENE_TITLE_SCREEN;

}

void Engine::update() {

    if (m_currentSceneName != "") {
        m_sceneMap[m_currentSceneName]->update();
        
        if (m_sceneMap[m_currentSceneName]->shouldExit()) {
            m_shouldExit = true;
        }
    }
}

std::vector<Entity*> Engine::getEntities() {
    if (m_currentSceneName != "") {
        return m_sceneMap[m_currentSceneName]->getEntities();
    }
    return std::vector<Entity*>();
}

void Engine::changeScene(const char* sceneName) {
    Scene* currentScene = m_sceneMap[m_currentSceneName].get();

    if (currentScene) {
        setShouldClearScene(true);
    }

    m_currentSceneName = sceneName;

    Scene* newScene = m_sceneMap[m_currentSceneName].get();
    if (newScene) {
        for (Entity* e : newScene->getEntities()) {
            e->setDirty(true);
        }
    }


}