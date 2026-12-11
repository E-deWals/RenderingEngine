//
// Created by edewa on 08/12/2026.
//

#ifndef RAWENGINE_SHADERDATA_H
#define RAWENGINE_SHADERDATA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "light.h"

namespace core {
    class ShaderData
    {
    public:
        ShaderData(GLuint shaderProgram ,int lightCount, int textureCount);
        ~ShaderData();
        GLuint shaderProgram;
        GLint modelMatrixUniform;
        GLint viewMatrixUniform;
        GLint projectionMatrixUniform;

        //camera
        GLint cameraPositionUniform;

        //texture
        std::vector<GLint> textureUniforms;
        int textureCount;
        GLint textureCountUniform;

        //added for light
        int lightCount;
        GLint lightCountUniform;
        std::vector<GLint> lightTypeUniforms;
        std::vector<GLint> lightPositionUniforms;
        std::vector<GLint> lightDirectionUniforms;
        std::vector<GLint> lightColorUniforms;
        std::vector<GLint> lightIntensityUniforms;
        std::vector<GLint> lightAttenuationUniforms;
        std::vector<GLint> spotLightAngleUniforms;
        std::vector<GLint> spotLightFalloffUniforms;
        std::vector<GLint> sUniforms;
        void GetUniforms();
        void ApplyMatrixUniforms(glm::mat4 modelMatrix, glm::mat4 viewMatrix, glm::mat4 projectionMatrix) const;
        void ApplyLightUniforms(std::vector<Light*> lights) const;

        //camera
        void ApplyCameraPositionUniform(glm::vec3 cameraPosition) const;

        //textures
        void ApplyTextureUniform(GLuint texture, int index) const;

    };
} // core

#endif //RAWENGINE_SHADERDATA_H
