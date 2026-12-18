#pragma once
#include  "Entity.h"

namespace engine {
    class Player : public Entity{
    public:
        Player();
        void update(EntityContext dep) override;

    private:
    };

}