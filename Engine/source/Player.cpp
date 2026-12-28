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

    if (keyboard->isKeyDown(PLAYER_UP)) {
        m_position.y += speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(PLAYER_DOWN)) {
        m_position.y -= speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(PLAYER_LEFT)) {
        m_position.x -= speed;
        setDirty(true);
    }

    if (keyboard->isKeyDown(PLAYER_RIGHT)) {
        m_position.x += speed;
        setDirty(true);
    }

}