#include "engine.h"

using namespace engine;

Engine::Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse)
    : m_keyboard(keyboard)
    , m_timeManager(timeManager)
    , m_mouse(mouse)
    , m_playerEntity()
    , m_mainMenu() {

    m_Entities.push_back(&m_playerEntity);
    m_Entities.push_back(&m_mainMenu);

    m_mainMenu.addMenuItem("Start Game", []() { printf("Start Game\n"); });
    m_mainMenu.addMenuItem("Options", []() { printf("Options\n"); });
    m_mainMenu.addMenuItem("Exit", []() { printf("Exit\n"); });

}

void Engine::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;
    context.mouse = m_mouse;

    for (Entity* entity : m_Entities) {
        entity->update(context);
        if (entity->getChildren().size() > 0) {
            for (Entity* child : entity->getChildren()) {
                child->update(context);
            }
        }
    }

}