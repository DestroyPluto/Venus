#pragma once
#include "UIEntity.h"
#include "TextEntity.h"
#include <functional>

namespace engine {
    class Button : public UIEntity {
    public:
        Button() = delete;
        Button(std::string label, glm::vec3 position, glm::vec3 scale);
        virtual ~Button();
        virtual void update(EntityContext dep) override;
        void setOnHoverCallback(std::function<void(Button&, EntityContext)> callback);
        void setOnClickCallback(std::function<void(Button&, EntityContext)> callback);
    private:
        std::function<void(Button&, EntityContext)> onHoverCallback;
        std::function<void(Button&, EntityContext)> onClickCallback;
        TextEntity m_label;
    };

    
}