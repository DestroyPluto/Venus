#pragma once
#include <mutex>

namespace engine {
    class Mouse {
    public:
        Mouse();
        void setMousePosition(double x, double y);
        double getMouseX() const { return m_mouseX; }
        double getMouseY() const { return m_mouseY; }
        void setButton(int button, int action);
        bool isKeyDown(int button);
        bool getKeyPressed(int button);

        typedef enum {
            BUTTON_1 = 0,
            BUTTON_2 = 1,
            BUTTON_3 = 2,
            BUTTON_4 = 3,
            BUTTON_5 = 4,
            BUTTON_6 = 5,
            BUTTON_7 = 6,
            BUTTON_8 = 7,
            BUTTON_LAST = BUTTON_8,
            BUTTON_LEFT = BUTTON_1,
            BUTTON_RIGHT = BUTTON_2,
            BUTTON_MIDDLE = BUTTON_3,
        }Button;

    private:
        int* m_Buttons;
        std::mutex m_buttonsMutex;

        enum State {
            UNKNOWN = -1,
            RELEASE = 0,
            PRESS = 1,
            REPEAT = 2 //should probably not use this lol
        };

        double m_mouseX;
        double m_mouseY;
    };
}