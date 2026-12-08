//
// Created by edewa on 08/12/2026.
//

#ifndef RAWENGINE_SHADERDATA_H
#define RAWENGINE_SHADERDATA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace core {
    class ShaderData
    {
    public:
        ShaderData(GLuint shaderProgram);
        ~ShaderData();
        GLuint shaderProgram;
        GLint modelMatrixUniform;
        GLint viewMatrixUniform;
        GLint projectionMatrixUniform;

        void GetUniforms();
        void ApplyMatrixUniforms(glm::mat4 modelMatrix, glm::mat4 viewMatrix, glm::mat4 projectionMatrix) const;

    };
} // core

#endif //RAWENGINE_SHADERDATA_H
