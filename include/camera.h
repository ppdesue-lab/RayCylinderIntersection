#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class FPSCamera {
public:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;

    float yaw;
    float pitch;
    float speed;
    float sensitivity;

    FPSCamera(glm::vec3 position = glm::vec3(0.0f, 2.0f, 5.0f),
              glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
              float yaw = -90.0f,
              float pitch = -20.0f);

    glm::mat4 getViewMatrix() const;

    void processKeyboard(int key, float deltaTime);
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void updateCameraVectors();

    void moveForward(float deltaTime);
    void moveBackward(float deltaTime);
    void moveLeft(float deltaTime);
    void moveRight(float deltaTime);
    void moveUp(float deltaTime);
    void moveDown(float deltaTime);
};
