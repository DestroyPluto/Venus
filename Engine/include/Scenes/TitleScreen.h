#pragma once
#include "Scene.h"
#include "Menu.h"

namespace engine {

    class TitleScreen : public Scene {
    
    public:
        TitleScreen(std::shared_ptr<Keyboard> keyboard, std::shared_ptr<TimeManager> timeManager, std::shared_ptr<Mouse> mouse);

        virtual void update() override;

    private:
        Menu m_TitleMenu;

    };
}