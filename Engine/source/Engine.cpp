#include "engine.h"

using namespace engine;

Engine::Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager) 
    : m_keyboard(keyboard), m_timeManager(timeManager) {
    m_playerEntity = Player();
    m_Entities.push_back(&m_playerEntity);

    m_UIEntity = UIEntity();
    m_Entities.push_back(&m_UIEntity);

    m_UIEntity2 = UIEntity();
    m_UIEntity2.setText("Child Entity");

    m_UIEntity.addChild(&m_UIEntity2);
    
    m_UIEntity.setColour(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)); //set child entity to red color
    m_UIEntity.setScale(glm::vec3(120.0f, 48.0f, 1.0f));
}

void Engine::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;

    for (Entity* entity : m_Entities) {
        entity->update(context);
    }

}