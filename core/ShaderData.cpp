//
// Created by edewa on 08/12/2026.
//

#include "ShaderData.h"
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

namespace core
{
    ShaderData::ShaderData(GLuint shaderProgram)
    {
        this->shaderProgram = shaderProgram;
    }

    ShaderData::~ShaderData() = default;


    void ShaderData::GetUniforms()
    {
        std::string uniformLocation = "mvp.model";
        modelMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());
        uniformLocation = "mvp.view";
        viewMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());
        uniformLocation = "mvp.projection";
        projectionMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());
    }

    void ShaderData::ApplyMatrixUniforms(glm::mat4 modelMatrix, glm::mat4 viewMatrix, glm::mat4 projectionMatrix) const
    {
        glUseProgram(shaderProgram);
        glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, glm::value_ptr(modelMatrix));
        glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, glm::value_ptr(viewMatrix));
        glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    }

    
} // core