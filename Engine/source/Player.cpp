#include "Player.h"

using namespace engine;

Player::Player() : Entity() {
    //initialize player specific properties here
    m_scale = glm::vec3(5.0f, 5.0f, 1.0f);
}

void Player::update(EntityContext dep) {
    // Player-specific update logic
    Keyboard* keyboard = dep.keyboard.lock().get();
    TimeManager* timeManager = dep.timeManager.lock().get();


    float speed = 25.0f * timeManager->getDeltaTime(); // Movement speed

    if (keyboard->isKeyDown(Keyboard::KEY_W)) {
        m_position.y += speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(Keyboard::KEY_S)) {
        m_position.y -= speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(Keyboard::KEY_A)) {
        m_position.x -= speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(Keyboard::KEY_D)) {
        m_position.x += speed;
        setDirty(true);
    }

}