#pragma once
#include <memory>
#include "Keyboard.h"
#include "TimeManager.h"

namespace engine {
    typedef struct entityContext {
        std::weak_ptr<Keyboard> keyboard;
        std::weak_ptr<TimeManager> timeManager;
    } EntityContext;
}