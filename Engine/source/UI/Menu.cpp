#include "Menu.h"

using namespace engine;

Menu::Menu() : UIEntity(), m_background() {
    addChild(&m_background);
    m_background.setColour(glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
}

void Menu::update(EntityContext dep) {
    if (m_menuItems.size() <= 0 || !m_isActive) {
        return;
    }

    Keyboard* keyboard = dep.keyboard.lock().get();

    uint8_t newSelectedIndex = m_selectedIndex;

    if (keyboard->getKeyPressed(MENU_UP)) {
        newSelectedIndex--;
        if (newSelectedIndex < 0) {
            newSelectedIndex = m_menuItems.size() - 1;
        }
    }
    if (keyboard->getKeyPressed(MENU_DOWN)) {
        newSelectedIndex++;
        if (newSelectedIndex >= m_menuItems.size()) {
            newSelectedIndex = 0;
        }
    }

    if (newSelectedIndex != m_selectedIndex) {
        m_menuItems[m_selectedIndex]->setSelected(false);
        m_selectedIndex = newSelectedIndex;
        m_menuItems[m_selectedIndex]->setSelected(true);
        recalculatePositions();
    }

    if (keyboard->getKeyPressed(MENU_SELECT)) {
        m_menuItems[m_selectedIndex]->getCallback()();
    }

    //make sure we have something selected
    if (m_menuItems[m_selectedIndex]->isSelected() == false) {
        m_menuItems[m_selectedIndex]->setSelected(true);
        recalculatePositions();
    }

}

void Menu::addMenuItem(std::string label, std::function<void()> callback) {
    m_menuItems.push_back(std::make_unique<MenuItem>(label, callback));

    MenuItem* item = m_menuItems.back().get();

    setDirty(true);

    recalculatePositions();

    addChild(item);

}

void Menu::recalculatePositions() {
    float numItems = m_menuItems.size();
    
    float totalHeight = numItems * ((m_menuItems[0]->getScale().y) + m_spacing); //assume they are all the same height
    float width = 0.0f;
    
    for (const auto& item : m_menuItems) {
        float itemWidth = item->getMaxLength() + m_spacing;
        if (itemWidth > width) {
            width = itemWidth;
        }
    }

    for (int i = 0; i < m_menuItems.size(); i++){

        MenuItem* item = m_menuItems[i].get();
        float height = item->getScale().y;

        glm::vec3 position = glm::vec3(0.0f);
        position.y -= (height + m_spacing) * i;
        position.y += (totalHeight - height) / 2.0f;
        position.y -= m_spacing/2.0f;
        
        position.x = item->getScale().x / 2.0f;
        position.x -= width / 2.0f;
        position.x += m_spacing;


        item->setPosition(position);
    }

    

    m_background.setScale(glm::vec3(width, totalHeight, 1.0f));


}

void Menu::setSelectedIndex(uint8_t index) {
    if (index >= m_menuItems.size()) {
        return;
    }
    m_menuItems[m_selectedIndex]->setSelected(false);
    m_selectedIndex = index;
    m_menuItems[m_selectedIndex]->setSelected(true);
    recalculatePositions();
}
