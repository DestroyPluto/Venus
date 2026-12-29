#include "Scene.h"
#include "Engine.h"

using namespace engine;

Scene::Scene(SceneContext context)
    : m_keyboard(context.entityContext.keyboard)
    , m_timeManager(context.entityContext.timeManager)
    , m_mouse(context.entityContext.mouse)
    , m_engine(context.engine) {

}

void Scene::update() {

    EntityContext context;
    context.keyboard = m_keyboard;
    context.timeManager = m_timeManager;
    context.mouse = m_mouse;
    if (m_isPaused) {
        for (UIEntity* uiEntity : m_UIEntities) {
            if (uiEntity)
                updateEntity(uiEntity, context);
        }
    }
    else {
        for (Entity* entity : m_Entities) {
            if (entity)
                updateEntity(entity, context);
        }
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

void Scene::changeScene(const char* sceneName) {
    if (m_engine) {
        m_engine->changeScene(sceneName);
    }
}

void Scene::addUIEntity(UIEntity* uiEntity) {
    if (uiEntity) {
        m_UIEntities.push_back(uiEntity);
        m_Entities.push_back(uiEntity);
    }
}