#pragma once
#include "UIEntity.h"
#include "MenuItem.h"
#include <memory>

namespace engine {
    class Menu : public UIEntity {
    public:
        Menu();
        virtual void update(EntityContext dep) override;
        void addMenuItem(std::string label, std::function<void()> callback);
        void setActive(bool active) { m_isActive = active; setDirty(true); }

    private:
        std::vector<std::unique_ptr<MenuItem>> m_menuItems;
        bool m_isActive = true;
        float m_spacing = 10.0f; //spacing between menu items
        UIEntity m_background;
        void recalculatePositions();
        uint8_t m_selectedIndex = 0;

        constexpr static Keyboard::Key MENU_UP = Keyboard::KEY_UP;
        constexpr static Keyboard::Key MENU_DOWN = Keyboard::KEY_DOWN;
        constexpr static Keyboard::Key MENU_SELECT = Keyboard::KEY_ENTER;

    };
}