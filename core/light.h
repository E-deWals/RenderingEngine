//
// Created by edewa on 23/10/2026.
//

#pragma once
#include <glm/vec3.hpp>

namespace core {
    enum LightType {
        Directional = 0,
        Point = 1,
        Spot = 2,
        Ambient = 3
    };
    class Light {
    public:
        glm::vec3 lightPosition;
        LightType lightType;
        glm::vec3 attenuation;

        //Ambient variables
        float ambientIntensity;
        glm::vec3 ambientLightColour;

        // Diffuse variables
        glm::vec3 lightDirection; //Needs to be calculated from dot product object position and light position

        //Specular variables
        float s; //shiny amount; higher is smaller shine radius
        glm::vec3 specularColour;

        Light // constructor
        (
        glm::vec3 lightPosition,
        LightType lightType,
        glm::vec3 attenuation,
        float ambientIntensity,
        glm::vec3 ambientLightColour,
        glm::vec3 lightDirection,
        float s,
        glm::vec3 specularColour
        );
        ~Light(); // deconstructor
    };
}