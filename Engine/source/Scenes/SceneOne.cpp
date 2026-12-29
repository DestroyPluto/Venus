#include "SceneOne.h"

using namespace engine;

SceneOne::SceneOne(SceneContext context)
    : Scene(context) {
    m_pauseMenu.addMenuItem("Resume", [this]() { printf("Resume\n"); this->setPaused(false); m_pauseMenu.setActive(false);});
    m_pauseMenu.addMenuItem("Options", []() { printf("Options\n"); });
    m_pauseMenu.addMenuItem("Exit", [this]() { 
        printf("Exit\n"); 
        m_pauseMenu.setSelectedIndex(0);
        m_pauseMenu.setActive(false);
        changeScene(SCENE_TITLE_SCREEN); 
        });
    m_pauseMenu.setActive(false);

    addUIEntity(&m_pauseMenu);
}

void SceneOne::update() {
    Scene::update();

    if (m_keyboard->isKeyDown(Keyboard::KEY_ESCAPE)) {
        setPaused(true);
        m_pauseMenu.setActive(true);
        m_pauseMenu.setSelectedIndex(0);
    }
}