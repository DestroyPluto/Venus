#pragma once
#include  <memory>
#include "Keyboard.h"
#include  "TimeManager.h"
#include <vector>
#include "Entity.h"
#include "Player.h"
#include "UIEntity.h"


namespace engine {

    class Engine {
    public:

        Engine(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager);
        void update();

        std::vector<Entity*> getEntities() { return m_Entities; }

    private:
        std::shared_ptr<Keyboard> m_keyboard;
        std::shared_ptr<TimeManager> m_timeManager;

        std::vector<Entity*> m_Entities;

        Player m_playerEntity;
        UIEntity m_UIEntity; //just to test the implementaion
        UIEntity m_UIEntity2; //testing children
        
    };
}