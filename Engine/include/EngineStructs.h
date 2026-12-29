#pragma once
#include <memory>
#include "Keyboard.h"
#include "TimeManager.h"
#include "Mouse.h"

namespace engine {
    typedef struct entityContext {
        std::weak_ptr<Keyboard> keyboard;
        std::weak_ptr<TimeManager> timeManager;
        std::weak_ptr<Mouse> mouse;
    } EntityContext;

    typedef struct fontDetails {
        bool monospace;
        bool bold;
        bool italic;
        int size;
    } FontDetails;

    //just copied from renderingStructs.
        //probably not best to just copy and paste,but I don't want to include 
        //renderingStructs.h in engine, so for now this will do.
    typedef enum UIAnchor : uint8_t {
        UI_ANCHOR_TOP,
        UI_ANCHOR_BOTTOM,
        UI_ANCHOR_LEFT,
        UI_ANCHOR_RIGHT,
        UI_ANCHOR_CENTER
    } UIAnchor;

}