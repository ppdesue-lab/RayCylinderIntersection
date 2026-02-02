#include "camera.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

FPSCamera::FPSCamera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : position(position), worldUp(up), yaw(yaw), pitch(pitch),
      speed(10.0f), sensitivity(0.1f) {
    updateCameraVectors();
}

glm::mat4 FPSCamera::getViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

void FPSCamera::updateCameraVectors() {
    glm::vec3 front_temp;
    front_temp.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front_temp.y = sin(glm::radians(pitch));
    front_temp.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(front_temp);

    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void FPSCamera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (constrainPitch) {
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    updateCameraVectors();
}

void FPSCamera::moveForward(float deltaTime) {
    position += front * speed * deltaTime;
}

void FPSCamera::moveBackward(float deltaTime) {
    position -= front * speed * deltaTime;
}

void FPSCamera::moveLeft(float deltaTime) {
    position -= right * speed * deltaTime;
}

void FPSCamera::moveRight(float deltaTime) {
    position += right * speed * deltaTime;
}

void FPSCamera::moveUp(float deltaTime) {
    position += worldUp * speed * deltaTime;
}

void FPSCamera::moveDown(float deltaTime) {
    position -= worldUp * speed * deltaTime;
}

void FPSCamera::processKeyboard(int key, float deltaTime) {
    if (key == GLFW_KEY_W)
        moveForward(deltaTime);
    if (key == GLFW_KEY_S)
        moveBackward(deltaTime);
    if (key == GLFW_KEY_A)
        moveLeft(deltaTime);
    if (key == GLFW_KEY_D)
        moveRight(deltaTime);
    if (key == GLFW_KEY_SPACE)
        moveUp(deltaTime);
    if (key == GLFW_KEY_LEFT_CONTROL)
        moveDown(deltaTime);
}
