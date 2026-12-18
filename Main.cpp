#include <iostream>
#include "RenderingEngine.h"
#include "Keyboard.h"
#include <memory>
#include <thread>
#include "RenderingStructs.h"
#include "TimeManager.h"
#include <chrono>
#include "Engine.h"

using namespace rendering;
using namespace engine;

class Game {
public:

    Game() {
        m_renderingEngine = std::make_shared<RenderingEngine>();
        m_keyboard = std::make_shared<Keyboard>();
        m_timeManager = std::make_shared<TimeManager>();

        m_engine = std::make_shared<Engine>(m_keyboard, m_timeManager);

        m_renderingEngine->setKeyCallback([this](int key, int action) {
            //printf("Key callback: key=%d, action=%d\n", key, action);
            m_keyboard->setKey(key, action);
        });
        
    }

    void run() {
        bool shouldExit = false;
        
        //wait for rendering engine to initialize
        while (!m_renderingEngine->isInitialized()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

       
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto lastTime = std::chrono::high_resolution_clock::now();

        while(!shouldExit) {
            auto currentTime = std::chrono::high_resolution_clock::now();
            auto delta = std::chrono::duration_cast<std::chrono::nanoseconds>(currentTime - lastTime);
            lastTime = currentTime;

            uint64_t deltaTime = delta.count();
            m_timeManager->setDeltaTime(deltaTime);

            shouldExit = m_renderingEngine->shouldStop();

            if (m_keyboard->getKeyPressed(Keyboard::KEY_ESCAPE)) {
                shouldExit = true;
            }
            m_engine->update();
            if (m_engine->geEntities().size() > 0){
                createRenderingEntities(m_engine->geEntities());
            }
        }

        m_renderingEngine->close();

        printf("rendering thread closed\n");
    }

private:

    std::shared_ptr<RenderingEngine> m_renderingEngine;
    std::shared_ptr<TimeManager> m_timeManager;
    std::shared_ptr<Keyboard> m_keyboard;
    std::shared_ptr<Engine> m_engine;


    void createRenderingEntities(std::vector<Entity*> entities) {

        std::vector<DirtyEntity> dirtyEntities;
        
        for (Entity* e : entities) {

            if(!e->isDirty()){
                continue;
            }

            RenderingEntity ent{};
                
            ent.id = e->getId();
            ent.type = ENTITY_TYPE_SPRITE_WORLD;
            ent.transform.position = e->getPosition();
            ent.transform.rotation = e->getRotation();
            ent.transform.scale = e->getScale();
            ent.baseColour = e->getColour();

            dirtyEntities.push_back(ent);
            e->setDirty(false);

        }

        m_renderingEngine->setDirtyEnts(dirtyEntities);

    }

};

int main(int argc, char** argv) {
    Game game;
    game.run();
    return 0;
}