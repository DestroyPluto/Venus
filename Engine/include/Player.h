#pragma once
#include  "Entity.h"

namespace engine {
    class Player : public Entity{
    public:
        Player();
        void update(EntityContext dep) override;

    private:

        constexpr static Keyboard::Key PLAYER_UP = Keyboard::KEY_W;
        constexpr static Keyboard::Key PLAYER_DOWN = Keyboard::KEY_S;
        constexpr static Keyboard::Key PLAYER_LEFT = Keyboard::KEY_A;
        constexpr static Keyboard::Key PLAYER_RIGHT = Keyboard::KEY_D;
    };

}