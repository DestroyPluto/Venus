#pragma once
#include "Scene.h"
#include "Menu.h"

namespace engine {

    class TitleScreen : public Scene {
    
    public:
        TitleScreen(SceneContext context);

        virtual void update() override;

    private:
        Menu m_TitleMenu;

    };
}