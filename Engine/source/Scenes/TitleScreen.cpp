#include "TitleScreen.h"

using namespace engine;

TitleScreen::TitleScreen(SceneContext context)
    : Scene(context) {
    m_TitleMenu.addMenuItem("Start Game", [this]() { printf("Start Game\n"); changeScene(SCENE_SCENE_ONE); });
    m_TitleMenu.addMenuItem("Options", []() { printf("Options\n"); });
    m_TitleMenu.addMenuItem("Exit", [this]() { printf("Exit\n"); m_shouldExit = true; });

    addUIEntity(&m_TitleMenu);

}

void TitleScreen::update() {
    Scene::update();

}