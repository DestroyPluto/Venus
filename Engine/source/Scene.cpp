#include "Scene.h"

using namespace engine;

Scene::Scene(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse)
    : m_keyboard(keyboard)
    , m_timeManager(timeManager)
    , m_mouse(mouse) {

}

void Scene::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;
    context.mouse = m_mouse;

    for (Entity* entity : m_Entities) {
        if(entity)
            updateEntity(entity, context);
    }
}

void Scene::updateEntity(Entity* entity, EntityContext context) {
    entity->update(context);
    if (entity->getChildren().size() > 0) {
        for (Entity* child : entity->getChildren()) {
            updateEntity(child, context);
        }
    }
}