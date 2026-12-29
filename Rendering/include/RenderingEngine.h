#pragma once
#include <thread>
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <mutex>
#include <functional>
#include <glm/glm.hpp>
#include <unordered_map>
#include "RenderCommand.h"
#include "RenderingStructs.h"
#include "Shader.h"
#include "FontMap.h"
#include <memory>
#include "TextRenderCommand.h"
#include <variant>
#include <string>

namespace rendering {

    class RenderingEngine {
    public:
        RenderingEngine();
        void close();
        virtual ~RenderingEngine();
        bool isInitialized() const { return m_isInitialized.load(std::memory_order_acquire); }

        std::function<void(int, int)> m_keyCallback;
        std::function<void(double, double)> m_mouseCallback;
        std::function<void(int, int)> m_mouseButtonCallback;

        void setKeyCallback(std::function<void(int, int)> callback) { m_keyCallback = std::move(callback); }
        void setMouseCallback(std::function<void(double, double)> callback) { m_mouseCallback = std::move(callback); }
        void setMouseButtonCallback(std::function<void(int, int)> callback) { m_mouseButtonCallback = std::move(callback); }
        bool shouldStop() const { return m_shouldStop.load(std::memory_order_acquire); }
        void setDirtyEnts(std::vector<DirtyEntity> dirtyEnts);
        void clearRenderingEntities();
    private:
        void start();
        void renderLoop();

        void loadShaders();

        void loadFonts();

        void processDirtyEnts();

        void updateRenderCommand(const RenderingEntity& entity, RenderCommand& command);
        void createRenderCommands(const RenderingEntity& entity);
        void createBasicRenderCommand(const RenderingEntity& entity);
        void createScreenRenderCommand(const RenderingEntity& entity);
        void createTextRenderCommand(const RenderingEntity& entity);

        GLFWwindow* m_window = nullptr;

        std::atomic<bool>m_shouldStop{ false };
        std::atomic<bool>m_isInitialized{ false };
        std::atomic<bool>m_isDirtyEnts{ false };

        std::thread m_renderingThread;
        std::mutex m_RenderingMutex;

        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
        static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
        static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

        std::vector<DirtyEntity> m_dirtyEnts;
        std::unordered_map<uint64_t, std::unique_ptr<RenderCommand>> m_renderingEnts;
        
        std::unordered_map<std::string, std::shared_ptr<FontMap>> m_fontMaps;

        //render passess
        std::vector<RenderCommand*> m_UIEnts;
        std::vector<RenderCommand*> m_worldEnts;
        std::vector<TextRenderCommand*> m_textEnts;

        //Shaders
        std::shared_ptr<Shader> m_defaultShader;
        std::shared_ptr<Shader> m_UIShader;
        std::shared_ptr<Shader> m_textShader;

        float m_aspectRatio = 1.0f; // Default aspect ratio
        const float m_UIScale = 500.0f;

        glm::vec4 m_uiAnchors;
        bool m_updateUIAnchors = true;

    };
}