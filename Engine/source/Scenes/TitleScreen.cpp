#include "TitleScreen.h"

using namespace engine;

TitleScreen::TitleScreen(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse)
    : Scene(keyboard, timeManager, mouse) {
    m_TitleMenu.addMenuItem("Start Game", []() { printf("Start Game\n"); });
    m_TitleMenu.addMenuItem("Options", []() { printf("Options\n"); });
    m_TitleMenu.addMenuItem("Exit", [this]() { printf("Exit\n"); m_shouldExit = true; });

    m_Entities.push_back(&m_TitleMenu);
}

void TitleScreen::update() {
    Scene::update();

}