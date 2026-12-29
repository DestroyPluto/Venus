#include <iostream>
#include "RenderingEngine.h"
#include "Keyboard.h"
#include "Mouse.h"
#include <memory>
#include <thread>
#include "RenderingStructs.h"
#include "TimeManager.h"
#include <chrono>
#include "Engine.h"
#include "UIEntity.h"

using namespace rendering;
using namespace engine;

class Game {
public:

    Game() {
        m_renderingEngine = std::make_shared<RenderingEngine>();
        m_keyboard = std::make_shared<Keyboard>();
        m_timeManager = std::make_shared<TimeManager>();
        m_mouse = std::make_shared<Mouse>();
        m_engine = std::make_shared<Engine>(m_keyboard, m_timeManager, m_mouse);

        m_renderingEngine->setKeyCallback([this](int key, int action) {
            //printf("Key callback: key=%d, action=%d\n", key, action);
            m_keyboard->setKey(key, action);
        });
        m_renderingEngine->setMouseCallback([this](double x, double y) {
            //printf("Mouse callback: x=%f, y=%f\n", x, y);
            m_mouse->setMousePosition(x, y);
        });
        m_renderingEngine->setMouseButtonCallback([this](int button, int action) {
            m_mouse->setButton(button, action);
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

            shouldExit = m_renderingEngine->shouldStop() || m_engine->shouldExit();

            m_engine->update();

            if (m_engine->shouldClearScene()) {
                m_renderingEngine->clearRenderingEntities();
                m_engine->setShouldClearScene(false);
            }

            
            if (m_engine->getEntities().size() > 0){
                createRenderingEntities(m_engine->getEntities());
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
    std::shared_ptr<Mouse> m_mouse;


    void createRenderingEntities(std::vector<Entity*> entities) {

        std::vector<DirtyEntity> dirtyEntities;
        
        for (Entity* e : entities) {

            if(!e->isDirty()){
                continue;
            }

            handleEntity(e, dirtyEntities);


        }

        m_renderingEngine->setDirtyEnts(dirtyEntities);

    }

    void handleEntity(Entity* e, std::vector<DirtyEntity>& dirtyEntities) {

        if (e->isUIEntity()) {

            engine::UIEntity* uiEntity = static_cast<engine::UIEntity*>(e);
            rendering::UIEntity ent = createRenderingUIEntity(uiEntity);
            dirtyEntities.push_back(ent);
            e->setDirty(false);

            if (uiEntity->getText().length() > 0) {
                rendering::TextEntity textEnt = createRenderingTextEntity(uiEntity);
                dirtyEntities.push_back(textEnt);
            }

         
        }else{

            RenderingEntity ent = createRenderingEntity(e);
            dirtyEntities.push_back(ent);
            e->setDirty(false);
        }

        //handle children
        const std::vector<Entity*> children = e->getChildren();
        if (children.size() > 0) {
            for (Entity* child : children) {
                handleEntity(child, dirtyEntities);
            }
        }

    }

    RenderingEntity createRenderingEntity(Entity* e) const {
        RenderingEntity ent{};

        ent.id = e->getId().getGUIDAsInt();
        ent.type = ENTITY_TYPE_SPRITE_WORLD;
        ent.transform.position = e->getPosition();
        ent.transform.rotation = e->getRotation();
        ent.transform.scale = e->getScale();
        ent.baseColour = e->getColour();
        ent.isActive = e->isActive();
        return ent;
    }

    rendering::UIEntity createRenderingUIEntity(engine::UIEntity* e) const {
        rendering::UIEntity ent{};
        ent.id = e->getId().getGUIDAsInt();
        ent.type = ENTITY_TYPE_SPRITE_SCREEN;
        ent.transform.position = e->getPosition();
        ent.transform.rotation = e->getRotation();
        ent.transform.scale = e->getScale();
        ent.baseColour = e->getColour();
        ent.anchor = (rendering::UIAnchor)e->getAnchor();
        ent.isActive = e->isActive();
        return ent;
    }

    rendering::TextEntity createRenderingTextEntity(Entity* e) const {
        engine::UIEntity* uiEntity = static_cast<engine::UIEntity*>(e);
        rendering::TextEntity ent{};

        //text entities are childrend of the UI entity, so we create a new 
        //GUID for them based on the parent UI entity's GUID.
        GUID textGuid = GUID(uiEntity->getId());
        ent.id = textGuid.getGUIDAsInt();
        
        ent.type = ENTITY_TYPE_TEXT;
        ent.transform.position = calculateTextPosition(uiEntity);
        ent.transform.rotation = uiEntity->getRotation();
        ent.transform.scale = uiEntity->getScale();
        ent.baseColour = uiEntity->getFontColour();
        ent.anchor = (rendering::UIAnchor)uiEntity->getAnchor();
        ent.font = findFontType(uiEntity->getFontDetails()); 
        ent.text = uiEntity->getText();
        ent.isActive = uiEntity->isActive();
        return ent;
    }

    glm::vec3 calculateTextPosition(engine::UIEntity* e) const {
        glm::vec3 parentPos = e->getPosition();
        float parentWidth = e->getScale().x;
        float textHeight = e->getFontDetails().size;
        glm::vec3 textPos = parentPos;
        textPos.x -= parentWidth / 2.0f;
        textPos.y -= textHeight / 2.0f;
        return textPos;
    }

    //TODO: make this more elegant
    FontType findFontType(const FontDetails& fontDetails) const{
        static constexpr FontType fonts[2][2][4] = {
            { 
                {
                    FONT_MERRIWEATHER_24,
                    FONT_MERRIWEATHER_BOLD_24,
                    FONT_MERRIWEATHER_ITALIC_24,
                    FONT_MERRIWEATHER_BOLD_ITALIC_24
                },
                {
                    FONT_MERRIWEATHER_48,
                    FONT_MERRIWEATHER_BOLD_48,
                    FONT_MERRIWEATHER_ITALIC_48,
                    FONT_MERRIWEATHER_BOLD_ITALIC_48
                }
            },
            {
                {
                
                    FONT_IBM_PLEX_MONO_24,
                    FONT_IBM_PLEX_MONO_BOLD_24,
                    FONT_IBM_PLEX_MONO_ITALIC_24,
                    FONT_IBM_PLEX_MONO_BOLD_ITALIC_24
                },
                {
                    FONT_IBM_PLEX_MONO_48,
                    FONT_IBM_PLEX_MONO_BOLD_48,
                    FONT_IBM_PLEX_MONO_ITALIC_48,
                    FONT_IBM_PLEX_MONO_BOLD_ITALIC_48
                }
                
            }
        };

        int sizeIndex = fontDetails.size == 24 ? 0 : 1;
        const int styleIndex = (fontDetails.bold ? 1 : 0) + (fontDetails.italic ? 2 : 0);
        return fonts[fontDetails.monospace ? 1 : 0][sizeIndex][styleIndex];
    }

};

int main(int argc, char** argv) {
    Game game;
    game.run();
    return 0;
}