#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "core/mesh.h"
#include "core/assimpLoader.h"
#include "core/camera.h"
#include "core/texture.h"
#include "core/light.h"
#include "core/Scene.h"
#include "core/SceneObject.h"
#include "core/ShaderData.h"
#include "core/ShaderProgram.h"

//#define MAC_CLION
#define VSTUDIO

#ifdef MAC_CLION
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#endif

#ifdef VSTUDIO
// Note: install imgui with:
//     ./vcpkg.exe install imgui[glfw-binding,opengl3-binding]
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#endif

int g_width = 800;
int g_height = 600;

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void ProcessCameraInput(GLFWwindow *window, core::Camera &camera, float deltaTime) {
    glm::vec3 speed = glm::vec3(2.0f, 1.0f, 2.0f);

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
     speed *= 2.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.cameraPosition -= camera.cameraDirection * deltaTime * speed;
        camera.cameraTarget -= camera.cameraDirection * deltaTime * speed;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.cameraPosition += camera.cameraDirection * deltaTime * speed;
        camera.cameraTarget += camera.cameraDirection * deltaTime * speed;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.cameraPosition -= camera.cameraRight * deltaTime * speed;
        camera.cameraTarget -= camera.cameraRight * deltaTime * speed;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.cameraPosition += camera.cameraRight * deltaTime * speed;
        camera.cameraTarget += camera.cameraRight * deltaTime * speed;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        camera.cameraPosition += camera.cameraUp * deltaTime * speed;
        camera.cameraTarget += camera.cameraUp * deltaTime * speed;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        camera.cameraPosition -= camera.cameraUp * deltaTime * speed;
        camera.cameraTarget -= camera.cameraUp * deltaTime * speed;
    }
}


void framebufferSizeCallback(GLFWwindow *window,
                             int width, int height) {
    g_width = width;
    g_height = height;
    glViewport(0, 0, width, height);
}

std::string readFileToString(const std::string &filePath) {
    std::ifstream fileStream(filePath, std::ios::in);
    if (!fileStream.is_open()) {
        printf("Could not open file: %s\n", filePath.c_str());
        return "";
    }
    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    return buffer.str();
}

GLuint generateShader(const std::string &shaderPath, GLuint shaderType) {
    printf("Loading shader: %s\n", shaderPath.c_str());
    const std::string shaderText = readFileToString(shaderPath);
    const GLuint shader = glCreateShader(shaderType);
    const char *s_str = shaderText.c_str();
    glShaderSource(shader, 1, &s_str, nullptr);
    glCompileShader(shader);
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        printf("Error! Shader issue [%s]: %s\n", shaderPath.c_str(), infoLog);
    }
    return shader;
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(g_width, g_height, "LearnOpenGL", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    //Setup platforms
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 400");

    glEnable(GL_DEPTH_TEST);
    glFrontFace(GL_CCW);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    const GLuint modelVertexShader = generateShader("shaders/modelVertex.vs", GL_VERTEX_SHADER);
    const GLuint fragmentShader = generateShader("shaders/fragment.fs", GL_FRAGMENT_SHADER);

    core::ShaderProgram modelShaderProgram(modelVertexShader, fragmentShader);

    glDeleteShader(modelVertexShader);
    glDeleteShader(fragmentShader);

    core::Mesh quad = core::Mesh::generateQuad();
    core::Model quadModel({quad});
    quadModel.translate(glm::vec3(0,0,-2.5));
    quadModel.scale(glm::vec3(5, 5, 1));


    core::Model monkey = core::AssimpLoader::loadModel("models/nonormalmonkey.obj");
    core::Model suzanne = core::AssimpLoader::loadModel("models/sphere.fbx");
    core::Texture cmgtGatoTexture("textures/CMGaTo_crop.png");
    core::Texture bombaTexture("textures/bomba.png");
    glm::vec4 clearColor = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
    glClearColor(clearColor.r,
                 clearColor.g, clearColor.b, clearColor.a);

    core::Camera camera = core::Camera(glm::vec3(0.0f, 0.0f, 10.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    //VP

    // add lights here
    core::Light light
    (
        glm::vec3(0,0,0),
        core::Ambient,
        glm::vec3(0,0,0),
        0.1f,
        glm::vec4 (1.0f,0.5f,1.0,1),
        glm::vec3(1, 1, 0),
        128.0f,
        glm::vec4 (0.5f,0,0.2f,1),
        0,
        0
        );

    std::vector<core::Light*> lights; //declaring list
    lights.push_back(&light); // add to list
    lights.push_back(new core::Light
        (
        glm::vec3(0,0,1),
        core::Directional,
        glm::vec3(0,0,0),
        1.0f,
        glm::vec4 (1.0f,1.0f,1.0f,1),
        glm::vec3(-1, -1, 0.1f),
        128.0f,
        glm::vec4 (0.5f,0,0.2f,1),
        0,
        0
        ));

    lights.push_back(new core::Light
        (
        glm::vec3(0,0,5),
        core::Spot,
        glm::vec3(0,0,0),
        1.0f,
        glm::vec4 (1.0f,1.0f,1.0f,1),
        glm::vec3(-0.4f, -0.70f, 1),
        128.0f,
        glm::vec4 (0.5f,0,0.2f,1),
        13.5f,
        5
        ));

    lights.push_back(new core::Light
        (
        glm::vec3(3.0f,-3,-1),
        core::Point,
        glm::vec3(0,0.25f,0.25f),
        1.0f,
        glm::vec4 (1.0f,0.5f,0.0f,1),
        glm::vec3(-0.4f, -0.70f, 1),
        128.0f,
        glm::vec4 (0.5f,0,0.2f,1),
        0,
        0
        ));

//matrix MVP
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), static_cast<float>(g_width) / static_cast<float>(g_height), 0.1f, 100.0f);

    core::ShaderData modelShaderData(modelShaderProgram.shaderPogram, lights.size(), 1);
    modelShaderData.GetUniforms();

    //add objects to scene
    std::vector<core::SceneObject*> sceneObjects;
    sceneObjects.push_back(new core::SceneObject(&quadModel, &modelShaderData, {bombaTexture.getId()}));
    sceneObjects.push_back(new core::SceneObject(&suzanne, &modelShaderData, {cmgtGatoTexture.getId()}));

    //scene 2
    std::vector<core::SceneObject*> sceneObjects2;
    sceneObjects2.push_back(new core::SceneObject(&monkey, &modelShaderData, {bombaTexture.getId()}));

    std::vector<core::Scene*> scenes;
    scenes.push_back(new core::Scene(sceneObjects, lights));
    scenes.push_back(new core::Scene(sceneObjects2, lights));

    double currentTime = glfwGetTime();
    double finishFrameTime = 0.0;
    float deltaTime = 0.0f;
    float rotationStrength = 100.0f;
    printf("starting rendering loop\n");
    int sceneIndex = 0;


    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::Begin("Raw Engine v2");
        ImGui::Text("Hello :)");

        if (ImGui::Button("Scene Switcher")) {
            sceneIndex++;
            if (sceneIndex >= scenes.size())
            {
                sceneIndex = 0;
            }
        }
        ImGui::End();

        processInput(window);
        ProcessCameraInput(window, camera, deltaTime);
        glm::mat4 view = glm::lookAt(camera.cameraPosition, camera.cameraTarget, camera.cameraUp);
        suzanne.rotate(glm::vec3(0.0f, 1.0f, 0.0f), glm::radians(rotationStrength) * static_cast<float>(deltaTime));

        modelShaderData.ApplyLightUniforms(scenes.at(sceneIndex)->lights);
        modelShaderData.ApplyCameraPositionUniform(camera.cameraPosition);
        for (core::SceneObject* sceneObject : scenes.at(sceneIndex) -> sceneObjects) {
            sceneObject -> shaderData -> ApplyMatrixUniforms(sceneObject -> model -> getModelMatrix(), view, projection);
            for (int i = 0; i < sceneObject -> textures.size(); i++) {
                sceneObject -> shaderData -> ApplyTextureUniform(sceneObject -> textures.at(i), i);
            }
            sceneObject -> model -> render();
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
        finishFrameTime = glfwGetTime();
        deltaTime = static_cast<float>(finishFrameTime - currentTime);
        currentTime = finishFrameTime;
    }

    glDeleteProgram(modelShaderProgram.shaderPogram);
    lights.clear();
    scenes.clear();
    sceneObjects.clear();
    sceneObjects2.clear();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}