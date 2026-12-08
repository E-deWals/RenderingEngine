//
// Created by edewa on 09/10/2026.
//

#include "camera.h"
#include <glm/geometric.hpp>

namespace core {
    Camera::Camera(glm::vec3 position, glm::vec3 target){
        Camera::cameraPosition = position;
        Camera::cameraTarget = target;
        Camera::cameraDirection = glm::normalize(cameraPosition - cameraTarget);
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
        Camera::cameraRight = glm::normalize(glm::cross(up, cameraDirection));
        Camera::cameraUp = glm::cross(cameraDirection, cameraRight);
    }
} // core