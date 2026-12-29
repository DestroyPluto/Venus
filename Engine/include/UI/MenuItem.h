#pragma once
#include "UIEntity.h"
#include <functional>
#include "TextEntity.h"

namespace engine {

    class MenuItem : public UIEntity {
    public:
        MenuItem(std::string label, std::function<void()> callback);
        virtual void  update(EntityContext dep) override {};
        void setSelected(bool selected);
        bool isSelected() { return m_isSelected; }
        std::function<void()> getCallback() { return m_callback; }
        float getMaxLength() { return (selectedPrefix.length() + m_baseLabelText.length()) * 30.0f; } //approximate length of the prefix text, this is a rough estimate and should be improved later.
    private:
        std::function<void()> m_callback;
        TextEntity m_label;
        bool m_isSelected;
        std::string m_baseLabelText = "";
        std::string selectedPrefix = "> ";
        void calculateLength();
    };
}