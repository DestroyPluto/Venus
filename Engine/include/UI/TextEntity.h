#pragma once
#include "UIEntity.h"

namespace engine {
    class TextEntity : public UIEntity {
    public:
        TextEntity(std::string text, FontDetails fontDetails);
        TextEntity(std::string text, bool monospace, bool bold, bool italic, int size);
        
        virtual void update(EntityContext dep) override {};
        void setFontDetails(const FontDetails& fontDetails) { m_fontDetails = fontDetails; setDirty(true); }
        void setFontColour(const glm::vec4& fontColour) { m_fontColour = fontColour; setDirty(true); }
    private:
    };
}