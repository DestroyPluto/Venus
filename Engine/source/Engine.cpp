#include "engine.h"

using namespace engine;

Engine::Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse) 
    : m_keyboard(keyboard)
    , m_timeManager(timeManager)
    , m_mouse(mouse) 
    , m_UIEntity("Click Me", glm::vec3(100.0f, 100.0f, 0.0f), glm::vec3(230.0f, 60.0f, 1.0f)) {

    m_playerEntity = Player();
    m_Entities.push_back(&m_playerEntity);

    m_Entities.push_back(&m_UIEntity);

    m_UIEntity.setOnClickCallback([](Button& b, EntityContext dep) {
        printf("Button clicked\n");
    });

}

void Engine::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;
    context.mouse = m_mouse;

    for (Entity* entity : m_Entities) {
        entity->update(context);
    }


}