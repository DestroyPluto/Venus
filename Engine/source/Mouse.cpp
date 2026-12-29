#include "Mouse.h"

using namespace engine;

Mouse::Mouse() {
    m_Buttons = (int*)calloc(BUTTON_LAST + 1, sizeof(int));
    if (!m_Buttons) {
        printf("Failed to initialize mouse button cache!");
    }
    m_mouseX = 0.0;
    m_mouseY = 0.0;
}

void Mouse::setMousePosition(double x, double y) {
    std::lock_guard<std::mutex> lock(m_buttonsMutex);
    m_mouseX = x;
    m_mouseY = y;
}

void Mouse::setButton(int button, int action) {
    std::lock_guard<std::mutex> lock(m_buttonsMutex);
    if (button > BUTTON_LAST || button < 0) {
        printf("Mouse button %d is out of range!", button);
        return;
    }
    if (m_Buttons[button] == PRESS && action != RELEASE) {
        //we already registered this button as pressed, so it must be a repeat
        m_Buttons[button] = REPEAT;
        return;
    }
    //we only care if it was pressed or released
    if (action == UNKNOWN || action == REPEAT)
        return;
    m_Buttons[button] = action;
}

bool Mouse::isKeyDown(int button) {
    std::lock_guard<std::mutex> lock(m_buttonsMutex);
    return (m_Buttons[button] == PRESS || m_Buttons[button] == REPEAT);
}

bool Mouse::getKeyPressed(int button) {
    std::lock_guard<std::mutex> lock(m_buttonsMutex);
    if (m_Buttons[button] == PRESS) {
        m_Buttons[button] = REPEAT;  // Consume the button press
        return true;
    }
    return false;
}