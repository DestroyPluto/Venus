#include "MenuItem.h"

using namespace engine;

MenuItem::MenuItem(std::string label, std::function<void()> callback) : UIEntity()
, m_callback(callback), m_label(label, true, false, false, 48) 
{
    float length = label.length() * 30.0f; //approximate length of the text, this is a rough estimate and should be improved later.
    setScale(glm::vec3(length, 65.0f, 1.0f));
    addChild(&m_label);
    m_baseLabelText = label;
    m_isSelected = false;
    //setColour(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
    
}


void MenuItem::setSelected(bool selected) {
    if (m_isSelected == selected) {
        return; //no change
    }

    m_isSelected = selected;
    
    if(m_isSelected) {
        m_label.setText("> " + m_baseLabelText);
    } else {
        m_label.setText(m_baseLabelText);
    }
    m_label.setDirty(true);
    calculateLength();

}


void MenuItem::calculateLength() {
    float length = m_label.getText().length() * 30.0f; //approximate length of the text, this is a rough estimate and should be improved later.
    setScale(glm::vec3(length, 65.0f, 1.0f));
    setDirty(true);
}