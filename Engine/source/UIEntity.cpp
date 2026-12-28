#include "UIEntity.h"

using namespace engine;

UIEntity::UIEntity() : Entity() {
    m_isUIEntity = true;
    m_anchor = UI_ANCHOR_CENTER; //default to center, can be changed later.
    m_fontDetails = { false, false, false, 24 }; //default font details
    m_text = "Hello World!"; //default to empty string
    m_scale = glm::vec3(100.0f, 100.0f, 100.0f);
    m_colour = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f); //default to grey color
}