#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include "Geometry.h"
#include "RenderingStructs.h"
#include "Shader.h"
#include <glm/matrix.hpp>

namespace rendering {

    class RenderCommand {
    public:
        RenderCommand(const RenderingEntity& entity, std::weak_ptr<Shader> shader);
        virtual void update(const RenderingEntity& entity);
        virtual void execute();
        virtual ~RenderCommand() = default;

    protected:
        float clampToLayer(float z, EntityType type);
        std::weak_ptr<Shader> m_shader;
        glm::vec4 m_vertexColour;


    private:
        uint32_t m_globalID;
        //geometry?
        std::unique_ptr<Geometry> m_geometry;
        glm::mat4 m_modelMatrix;
        //just a square for now.
        std::vector<float> m_DefaultVertexData {-0.5f, -0.5f, 0.0f,
                                                -0.5f,  0.5f, 0.0f, 
                                                 0.5f,  0.5f, 0.0f, 
        
                                                -0.5f, -0.5f, 0.0f, 
                                                 0.5f,  0.5f, 0.0f, 
                                                 0.5f, -0.5f, 0.0f};



    };
}