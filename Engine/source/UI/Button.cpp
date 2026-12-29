#include "Button.h"
using namespace engine;

Button::Button(std::string label, glm::vec3 position, glm::vec3 scale) : UIEntity() 
, m_label(label, true, false, false, 48) {
    setPosition(position);

    addChild(&m_label);
    setScale(scale);
    setColour(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    //m_label.setFontColour(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

}


void Button::update(EntityContext dep) {

    float left = m_position.x - (m_scale.x / 2.0f);
    float right = m_position.x + (m_scale.x / 2.0f);
    float top = m_position.y + (m_scale.y / 2.0f);
    float bottom = m_position.y - (m_scale.y / 2.0f);

    float mouseX = dep.mouse.lock()->getMouseX();
    float mouseY = dep.mouse.lock()->getMouseY();
    bool isHovered = (mouseX >= left && mouseX <= right && mouseY >= bottom && mouseY <= top);
    bool isClicked = isHovered && dep.mouse.lock()->getKeyPressed(Mouse::BUTTON_LEFT);
  
    if (isHovered) {
        if (onHoverCallback) {
            onHoverCallback(*this, dep);
        }
    }
    
    if (isClicked) {
        if (onClickCallback) {
            onClickCallback(*this, dep);
        }
    }
}

void Button::setOnHoverCallback(std::function<void(Button&, EntityContext)> callback) {
    onHoverCallback = callback;
}

void Button::setOnClickCallback(std::function<void(Button&, EntityContext)> callback) {
    onClickCallback = callback;
}

Button::~Button(){

}