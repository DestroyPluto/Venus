#include "RenderingEngine.h"
#include <cassert>
#include "glm/gtc/matrix_transform.hpp"
#include "TextRenderCommand.h"

using namespace rendering;

void RenderingEngine::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    RenderingEngine* renderingEngine = static_cast<RenderingEngine*>(glfwGetWindowUserPointer(window));
    if(!renderingEngine->m_keyCallback){
        return;
    }
    renderingEngine->m_keyCallback(key, action);
}

void RenderingEngine::mouse_callback(GLFWwindow* window, double xPos, double yPos) {
    RenderingEngine* renderingEngine = static_cast<RenderingEngine*>(glfwGetWindowUserPointer(window));
    if(!renderingEngine->m_mouseCallback){
        return;
    }

    int windowX;
    int windowY;

    glfwGetWindowSize(window, &windowX, &windowY);
    //x and y to clip coords
    float x = 2 * ((float)xPos / (float)windowX) - 1;
    float y = 2 * ((float)yPos / (float)windowY) - 1;
    y = -y;
    renderingEngine->m_mouseCallback(x, y);
}

void RenderingEngine::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    RenderingEngine* renderingEngine = static_cast<RenderingEngine*>(glfwGetWindowUserPointer(window));
    if(!renderingEngine->m_mouseButtonCallback){
        return;
    }
    renderingEngine->m_mouseButtonCallback(button, action);
}

void RenderingEngine::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    RenderingEngine* renderingEngine = static_cast<RenderingEngine*>(glfwGetWindowUserPointer(window));
    if (renderingEngine) {
        renderingEngine->m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        glViewport(0, 0, width, height);
    }
}

RenderingEngine::RenderingEngine() {
    m_renderingThread = std::thread(&RenderingEngine::start, this);
}

void RenderingEngine::start() {
    // Rendering loop
    printf("Starting Rendering thread with id: %ld\n", std::this_thread::get_id()._Get_underlying_id());

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(800, 600, "Venus", NULL, NULL);
    m_aspectRatio = 800.0f / 600.0f;

    if (m_window == NULL) {
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(m_window);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        return;
    }

    glfwSetKeyCallback(m_window, key_callback);
    glfwSetCursorPosCallback(m_window, mouse_callback);
    glfwSetMouseButtonCallback(m_window, mouse_button_callback);

    glfwSetWindowUserPointer(m_window, this);

    glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);

    loadShaders();
    loadFonts();

    m_isInitialized.store(true, std::memory_order_release);

    renderLoop();

    close();

}

void RenderingEngine::setDirtyEnts(std::vector<DirtyEntity> dirtyEnts) {
    std::lock_guard<std::mutex> lock(m_RenderingMutex);
    m_dirtyEnts.insert(m_dirtyEnts.end(), std::make_move_iterator(dirtyEnts.begin()), std::make_move_iterator(dirtyEnts.end()));
    m_isDirtyEnts.store(true, std::memory_order_release);
}

void RenderingEngine::renderLoop() {
    while (!glfwWindowShouldClose(m_window)) {
        if (m_shouldStop.load(std::memory_order_acquire)) {
            glfwSetWindowShouldClose(m_window, true);
            continue;
        }
        if (m_isDirtyEnts.load(std::memory_order_acquire)) {
            processDirtyEnts();
        }

        glm::mat4 projection = glm::ortho(-m_aspectRatio * m_UIScale, m_aspectRatio * m_UIScale, -m_UIScale, m_UIScale, RENDER_LAYER_MIN, RENDER_LAYER_MAX);
        //set global shader uniforms
        m_defaultShader->setUniform("projection", projection);

        glm::mat4 textProjection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, RENDER_LAYER_MIN, RENDER_LAYER_MAX);
        m_textShader->setUniform("projection", projection);
        
        //global view matrix as well
        glm::mat4 view = glm::mat4(1.0f);
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -RENDER_LAYER_MAX)); // Move the camera back along the z-axis
        m_defaultShader->setUniform("view", view);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        //Render the scene
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
     
        for (RenderCommand* command : m_worldEnts) {
            command->execute();
        }

        for (RenderCommand* command : m_UIEnts) {
            command->execute();
        }

        for (RenderCommand* command : m_textEnts) {
            command->execute();
        }
        

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

void RenderingEngine::processDirtyEnts() {
    std::lock_guard<std::mutex> lock(m_RenderingMutex);
    for (const auto& entity : m_dirtyEnts) {
        
        std::visit([&](const auto& entity) {
            auto it = m_renderingEnts.find(entity.id);
            if (it != m_renderingEnts.end()) {
                // Update existing render command
                updateRenderCommand(entity, *it->second);
                return;
            }

            createRenderCommands(entity);
            printf("Created Entity with ID: %d\n", entity.id);

            }, entity);

        //check if render command exists for this entity
        
    }
    m_dirtyEnts.clear();
    m_isDirtyEnts.store(false, std::memory_order_release);
}

void RenderingEngine::updateRenderCommand(const RenderingEntity& entity, RenderCommand& command) {
    command.update(entity);
}

void RenderingEngine::createBasicRenderCommand(const RenderingEntity& entity) {
    auto [it, inserted] = m_renderingEnts.emplace(std::make_pair(entity.id, std::make_unique<RenderCommand>(entity, m_defaultShader)));

    m_worldEnts.push_back(it->second.get());
}

void RenderingEngine::createScreenRenderCommand(const RenderingEntity& entity) {
    auto [it, inserted] = m_renderingEnts.emplace(std::make_pair(entity.id, std::make_unique<RenderCommand>(entity, m_defaultShader)));
    
    m_UIEnts.push_back(it->second.get());
}

void RenderingEngine::createTextRenderCommand(const RenderingEntity& entity) {

    TextEntity textEntity = static_cast<const TextEntity&>(entity);

    auto fontMapIt = m_fontMaps.find(textEntity.font.key);

    if (fontMapIt == m_fontMaps.end()) {
        printf("Font map not found for path: %s\n", textEntity.font.fontPath);
        return;
    }

    std::weak_ptr<FontMap> fontMap = fontMapIt->second;

    auto [it, inserted] = m_renderingEnts.emplace(std::make_pair(entity.id, 
        std::make_unique<TextRenderCommand>(textEntity,
            m_textShader, fontMap
            )));

    m_textEnts.push_back(static_cast<TextRenderCommand*>(it->second.get()));
}

void RenderingEngine::createRenderCommands(const RenderingEntity& entity) {

    switch (entity.type) {
    case ENTITY_TYPE_SPRITE_SCREEN:
        createScreenRenderCommand(entity);
        break;
    case ENTITY_TYPE_TEXT:
        createTextRenderCommand(entity);
        break;
    default:
        createBasicRenderCommand(entity);
        break;
    }

}

void RenderingEngine::loadShaders() {
    m_defaultShader = std::make_shared<Shader>("shaders/Basic.vert", "shaders/Basic.frag");
    m_textShader = std::make_shared<Shader>("shaders/Text.vert", "shaders/Text.frag");
}

void RenderingEngine::close() {
    m_shouldStop.store(true, std::memory_order_release);
}

void RenderingEngine::loadFonts() {
    m_fontMaps.emplace(std::string(FONT_ARIAL_48.key), std::make_shared<FontMap>(FONT_ARIAL_48));
    m_fontMaps.emplace(std::string(FONT_ARIAL_24.key), std::make_shared<FontMap>(FONT_ARIAL_24));
}

RenderingEngine::~RenderingEngine() {
    glfwTerminate();
    if (m_renderingThread.joinable()) {
        m_renderingThread.join();
    }
}