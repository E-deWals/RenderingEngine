//
// Created by edewa on 09/10/2026.
//

#pragma once
#include <glm/vec3.hpp>

namespace core {
    class Camera
    {
        public:
        glm::vec3 cameraPosition;
        glm::vec3 cameraTarget;
        glm::vec3 cameraDirection;
        glm::vec3 cameraRight;
        glm::vec3 cameraUp;
        Camera(glm::vec3 position, glm::vec3 target);
    };
} // core


