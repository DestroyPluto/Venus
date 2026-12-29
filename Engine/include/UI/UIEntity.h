#pragma once
#include "Entity.h"

namespace engine {
    class UIEntity : public Entity {

    public:
        UIEntity();
        virtual void  update(EntityContext dep) override {};

        uint8_t getAnchor() const { return m_anchor; }
        std::string getText() const { return m_text; }
        FontDetails getFontDetails() const { return m_fontDetails; }
        glm::vec4 getFontColour() const { return m_fontColour; }
        void setText(const std::string& text) { m_text = text; setDirty(true); }
    protected:
        std::string m_text;
        FontDetails m_fontDetails;
    private:
        UIAnchor m_anchor = UI_ANCHOR_CENTER; //default to center, can be changed later.
        glm::vec4 m_fontColour = glm::vec4(1.0f, 1.0f, 0.5f, 1.0f); //default to yellow color
    };
}