#include <iostream>
#include "RenderingEngine.h"
#include "Keyboard.h"
#include <memory>
#include <thread>
#include "RenderingStructs.h"
#include "TimeManager.h"
#include <chrono>

using namespace rendering;
using namespace engine;

class Game {
public:

    Game() {
        m_renderingEngine = std::make_shared<RenderingEngine>();
        m_keyboard = std::make_shared<Keyboard>();

        m_renderingEngine->setKeyCallback([this](int key, int action) {
            //printf("Key callback: key=%d, action=%d\n", key, action);
            m_keyboard->setKey(key, action);
        });
        
        //dummy entity for testing
        m_entity = RenderingEntity {
            1,
            ENTITY_TYPE_SPRITE_WORLD,
            
            glm::vec4(1.0f, 0.0f, 0.0f, 1.0f),
            {
                glm::vec3(1.0f, 0.0f, 1.0f),
                glm::vec3(0.0f, 0.0f, 45.0f),
                glm::vec3(2.0f, 2.0f, 1.0f)
            },
        };

        m_UIEntity = UIEntity{
            2,
            ENTITY_TYPE_SPRITE_SCREEN,
            glm::vec4(0.0f, 1.0f, 0.0f, 1.0f),
            {
                glm::vec3(0.0f, 0.0f, 1.0f),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(50.0f, 50.0f, 1.0f)
            },
            UI_ANCHOR_LEFT
        };

        m_backgroundEntity = RenderingEntity{
            3,
            ENTITY_TYPE_BACKGROUND,
            glm::vec4(0.0f, 0.0f, 1.0f, 1.0f),
            {
                glm::vec3(0.0f, 0.0f, 1.0),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(60.0f, 60.0f, 1.0f)
            },
        };

        m_textEntity = TextEntity{
            4,
            ENTITY_TYPE_TEXT,
            glm::vec4(1.0f, 1.0f, 1.0f, 1.0f),
            {
                glm::vec3(0.0f, 0.0f, 1.0),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(1.0, 1.0f, 1.0f)
            },
            UI_ANCHOR_LEFT,
            FONT_IBM_PLEX_MONO_BOLD_ITALIC_48,
            "HelloWorld!",
        };


    }

    void run() {
        bool shouldExit = false;
        
        //wait for rendering engine to initialize
        while (!m_renderingEngine->isInitialized()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        m_renderingEngine->setDirtyEnts({m_entity, m_UIEntity, m_backgroundEntity, m_textEntity});
        std::shared_ptr<TimeManager> updateTime = std::make_shared<TimeManager>();
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto lastTime = std::chrono::high_resolution_clock::now();

        while(!shouldExit) {
            auto currentTime = std::chrono::high_resolution_clock::now();
            auto delta = std::chrono::duration_cast<std::chrono::nanoseconds>(currentTime - lastTime);
            lastTime = currentTime;

            uint64_t deltaTime = delta.count();
            updateTime->setDeltaTime(deltaTime);

            shouldExit = m_renderingEngine->shouldStop();

            if (m_keyboard->getKeyPressed(Keyboard::KEY_ESCAPE)) {
                shouldExit = true;
            }
            //update game

            float speed = 10.0f;
            //just to test the rendering engine, move the entity up when W is pressed.
            if (m_keyboard->isKeyDown(Keyboard::KEY_W)) {
                m_entity.transform.position.y += (speed * updateTime->getDeltaTime());
                m_renderingEngine->setDirtyEnts({ m_entity });
            }

            if (m_keyboard->isKeyDown(Keyboard::KEY_S)) {
                m_entity.transform.position.y -= (speed * updateTime->getDeltaTime());
                m_renderingEngine->setDirtyEnts({ m_entity });
            }
            
        }

        //printf("running main thread with id: %ld\n", std::this_thread::get_id()._Get_underlying_id());

        m_renderingEngine->close();

        printf("rendering thread closed\n");
    }

private:

    std::shared_ptr<RenderingEngine> m_renderingEngine;
    std::shared_ptr<Keyboard> m_keyboard;

    RenderingEntity m_entity;
    UIEntity m_UIEntity;
    TextEntity m_textEntity;
    RenderingEntity m_backgroundEntity;

};

int main(int argc, char** argv) {
    Game game;
    game.run();
    return 0;
}