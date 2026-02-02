#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <random>

#include "shader.h"
#include "geometry.h"
#include "ray_cylinder.h"
#include "camera.h"

const unsigned int SCR_WIDTH = 1200;
const unsigned int SCR_HEIGHT = 800;

FPSCamera* camera = nullptr;
double lastX = SCR_WIDTH / 2.0;
double lastY = SCR_HEIGHT / 2.0;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);

int main() {
    glfwSetErrorCallback([](int error, const char* description) {
        std::cerr << "GLFW Error " << error << ": " << description << std::endl;
    });

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Ray-Cylinder Intersection", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE);
    glPointSize(8.0f);

    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");
    Shader axisShader("shaders/axis_vertex.glsl", "shaders/axis_fragment.glsl");
    Shader phongShader("shaders/phong_vertex.glsl", "shaders/phong_fragment.glsl");
    camera = new FPSCamera(glm::vec3(0.0f, 2.0f, 10.0f));

    glm::vec3 cylinderCenter(0.0f, 0.0f, 0.0f);
    glm::vec3 cylinderTopCenter(0.0f, 5.0f, 0.0f);
    float cylinderRadius = 2.0f;

    Cylinder cylinder(cylinderCenter, cylinderTopCenter, cylinderRadius);

    // Create multiple rays from different directions
    struct RayData {
        glm::vec3 origin;
        glm::vec3 direction;
        glm::vec4 color;
        Ray* rayObj;
        PointCloud* intersectionPoints;
        bool intersects;
    };

    std::vector<RayData> rays;
    
    // Random number generator
    std::mt19937 gen(42);  // Fixed seed for reproducibility
    std::uniform_real_distribution<float> dist(-10.0f, 10.0f);
    std::uniform_real_distribution<float> dirDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> colorDist(0.0f, 1.0f);
    
    // Generate 1000 random rays
    const int NUM_RAYS = 1000;
    const int NUM_RAYS_TO_DISPLAY = 10;
    for (int i = 0; i < NUM_RAYS; ++i) {
        glm::vec3 origin(dist(gen), dist(gen), dist(gen));
        glm::vec3 direction(dirDist(gen), dirDist(gen), dirDist(gen));
        
        // Skip if direction is too small
        if (glm::length(direction) < 0.1f) {
            direction = glm::vec3(1.0f, 0.0f, 0.0f);
        }
        
        // Random color
        glm::vec4 color(colorDist(gen), colorDist(gen), colorDist(gen), 1.0f);
        
        rays.push_back({
            origin,
            direction,
            color,
            nullptr,
            nullptr,
            false
        });
    }

    // Initialize intersection point clouds
    for (auto& rayData : rays) {
        rayData.intersectionPoints = new PointCloud();
    }


    AxisDisplay axisDisplay;

    auto updateIntersections = [&]() {
        int displayCount = 0;
        for (auto& rayData : rays) {
            IntersectionResult result = RayCylinderIntersection::intersect(
                rayData.origin, rayData.direction,
                cylinderCenter, cylinderTopCenter,
                cylinderRadius
            );

            rayData.intersects = result.intersects;
            rayData.intersectionPoints->clear();
            
            if (result.intersects) {
               

                rayData.rayObj = new Ray(rayData.origin, rayData.direction);
                for (const auto& point : result.points) {
                    rayData.intersectionPoints->addPoint(point);
                }
            }
            rayData.intersectionPoints->updateMesh();
        }
    };

    auto updateIntersection = [&]() {
        updateIntersections();
    };

    updateIntersection();

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    std::cout << "=== FPS Camera Controls ===" << std::endl;
    std::cout << "W/A/S/D - Move forward/left/backward/right" << std::endl;
    std::cout << "SPACE - Move up, CTRL - Move down" << std::endl;
    std::cout << "Mouse - Look around, ESC - Exit" << std::endl;
    std::cout << "Axis: Red=X, Green=Y, Blue=Z" << std::endl;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera->getViewMatrix();

        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        // Render axis display with separate shader

        glLineWidth(1.0f);
        axisShader.use();
        axisShader.setMat4("projection", projection);
        axisShader.setMat4("view", view);
        axisDisplay.render();

        // Render cylinder with Phong shading
        phongShader.use();
        phongShader.setMat4("projection", projection);
        phongShader.setMat4("view", view);
        glm::mat4 model = glm::mat4(1.0f);
        phongShader.setMat4("model", model);
        phongShader.setVec3("objectColor", glm::vec3(0.2f, 0.8f, 0.2f));
        phongShader.setVec3("lightPos", glm::vec3(5.0f, 5.0f, 5.0f));
        phongShader.setVec3("viewPos", camera->position);
        phongShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        cylinder.render();
        //phongShader.setVec3("objectColor", glm::vec3(1.0f, 0.8f, 0.2f));
        cylinder.renderCaps();

        // Switch back to main shader for other objects
        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        // Render ray lines that intersect with cylinder
        int rayCount = 0;
        glLineWidth(2.0f);
        for (const auto& rayData : rays) {
            if (rayData.intersects ) {
                shader.setVec4("color", rayData.color);
                rayData.rayObj->render();
                rayCount++;
            }
        }
        glLineWidth(1.0f);

        // Render intersection points for all rays in white
        glPointSize(8.0f);
        shader.setVec4("color", glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
        for (const auto& rayData : rays) {
            if (rayData.intersects) {
                rayData.intersectionPoints->render();
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete camera;
    
    // Cleanup ray objects and intersection point clouds
    for (auto& rayData : rays) {
        if (rayData.rayObj) {
            delete rayData.rayObj;
        }
        delete rayData.intersectionPoints;
    }
    
    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera->moveForward(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera->moveBackward(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera->moveLeft(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera->moveRight(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera->moveUp(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera->moveDown(deltaTime);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    double xoffset = xpos - lastX;
    double yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera->processMouseMovement(static_cast<float>(xoffset), static_cast<float>(yoffset));
}
