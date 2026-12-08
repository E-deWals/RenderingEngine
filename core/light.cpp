//
// Created by edewa on 23/10/2026.
//
#include "light.h"

namespace core {
    Light::Light(
        glm::vec3 lightPosition,
        LightType lightType,
        glm::vec3 attenuation,
        float intensity,
        glm::vec3 ambientLightColour,
        glm::vec3 lightDirection,
        float s,
        glm::vec3 specularColour,
        float spotLightAngle,
        float spotLightFalloff)
    {

        this -> lightPosition = lightPosition;
        this -> lightType = lightType;
        this -> attenuation = attenuation;
        this -> ambientIntensity = intensity;
        this -> ambientLightColour = ambientLightColour;
        this -> lightDirection = lightDirection;
        this -> s = s;
        this -> specularColour = specularColour;
        this -> spotLightAngle = spotLightAngle;
        this -> spotLightFalloff = spotLightFalloff;
    }

    Light::~Light() = default;
}




