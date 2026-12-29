#pragma once
#include "Scene.h"
#include "Player.h"
#include "Menu.h"

namespace engine {
    class SceneOne : public Scene {

    public:
        SceneOne(SceneContext context);
        virtual void update() override;
    private:
        Player m_player;
        Menu m_pauseMenu;
    };
}