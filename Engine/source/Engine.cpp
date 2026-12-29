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
    m_mainMenu.addMenuItem("Exit", [this]() { printf("Exit\n"); m_shouldExit = true; });

}

void Engine::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;
    context.mouse = m_mouse;

    if (m_keyboard->getKeyPressed(Keyboard::KEY_ESCAPE)) {
        m_mainMenu.setActive(!m_mainMenu.isActive());
    }

    for (Entity* entity : m_Entities) {
        updateEntity(entity, context);
    }

}

void Engine::updateEntity(Entity* entity, EntityContext context) {
    entity->update(context);
    if (entity->getChildren().size() > 0) {
        for (Entity* child : entity->getChildren()) {
            updateEntity(child, context);
        }
    }
}