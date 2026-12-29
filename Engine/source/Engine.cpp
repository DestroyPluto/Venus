#include "engine.h"
#include "TitleScreen.h"

using namespace engine;

Engine::Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse)
    : m_keyboard(keyboard)
    , m_timeManager(timeManager)
    , m_mouse(mouse)
    {

    m_sceneMap.emplace("TitleScreen", std::make_unique<TitleScreen>(keyboard, timeManager, mouse));
    m_currentSceneName = "TitleScreen";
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