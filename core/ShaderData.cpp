//
// Created by edewa on 08/12/2026.
//

#include "ShaderData.h"
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

namespace core {
    ShaderData::ShaderData(GLuint shaderProgram, int lightCount, int textureCount)
    {
        this->shaderProgram = shaderProgram;
        this->lightCount = lightCount;
        this->lightCountUniform = glGetUniformLocation(shaderProgram, "lightCount");
        this->textureCount = textureCount;
        this->textureCountUniform = glGetUniformLocation(shaderProgram, "textureCount");
    }

    ShaderData::~ShaderData()
    {
        this->lightTypeUniforms.clear();
        this->lightPositionUniforms.clear();
        this->lightDirectionUniforms.clear();
        this->lightColorUniforms.clear();
        this->lightAttenuationUniforms.clear();
        this->spotLightAngleUniforms.clear();
        this->spotLightFalloffUniforms.clear();
        this->sUniforms.clear();
        this->textureUniforms.clear();
    }


    void ShaderData::GetUniforms() {
        std::string uniformLocation = "mvp.model";
        modelMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());
        uniformLocation = "mvp.view";
        viewMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());
        uniformLocation = "mvp.projection";
        projectionMatrixUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());

        //camera
        uniformLocation = "camera.position";
        cameraPositionUniform = glGetUniformLocation(shaderProgram, uniformLocation.c_str());

        //texture
        glUniform1i(textureCountUniform, textureCount);
        for (int i = 0; i < textureCount; i++)
        {
            uniformLocation = "textures[" + std::to_string(i) + "]";
            textureUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
        }

        //lights
        for (int i = 0; i < lightCount ; i++)
        {
            uniformLocation = "lights[" + std::to_string(i) + "].lightType";
            lightTypeUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].position";
            lightPositionUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].lightDirection";
            lightDirectionUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].color";
            lightColorUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].intensity";
            lightIntensityUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].attenuation";
            lightAttenuationUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].s";
            sUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));

            //spotlight only
            uniformLocation = "lights[" + std::to_string(i) + "].spotLightAngle";
            spotLightAngleUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
            uniformLocation = "lights[" + std::to_string(i) + "].spotLightFalloff";
            spotLightFalloffUniforms.push_back(glGetUniformLocation(shaderProgram, uniformLocation.c_str()));
        }
    }


        void ShaderData::ApplyMatrixUniforms(glm::mat4 modelMatrix, glm::mat4 viewMatrix, glm::mat4 projectionMatrix) const
        {
            glUseProgram(shaderProgram);
            glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, glm::value_ptr(modelMatrix));
            glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, glm::value_ptr(viewMatrix));
            glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
        }

        void ShaderData::ApplyLightUniforms(std::vector<Light*> lights) const
        {
            glUseProgram(shaderProgram);
            glUniform1i(lightCountUniform, lightCount);
            for (int i = 0; i < lightCount ; i++)
            {
                glUniform1i(lightTypeUniforms.at(i), lights.at(i)->lightType);
                glUniform3fv(lightPositionUniforms.at(i), 1, glm::value_ptr(lights.at(i)->lightPosition));
                glUniform3fv(lightDirectionUniforms.at(i), 1, glm::value_ptr(lights.at(i)->lightDirection));
                glUniform4fv(lightColorUniforms.at(i), 1, glm::value_ptr(lights.at(i)->ambientLightColour));
                glUniform1f(lightIntensityUniforms.at(i), lights.at(i)->ambientIntensity);
                glUniform1f(sUniforms.at(i), lights.at(i)->s);
                glUniform3fv(lightAttenuationUniforms.at(i), 1, glm::value_ptr(lights.at(i)->attenuation));

                //Spotlight only
                glUniform1f(spotLightAngleUniforms.at(i), lights.at(i)->spotLightAngle);
                glUniform1f(spotLightFalloffUniforms.at(i), lights.at(i)->spotLightFalloff);
             }
        }

    //camera position
    void ShaderData::ApplyCameraPositionUniform(glm::vec3 cameraPosition) const
    {
        glUseProgram(shaderProgram);
        glUniform3fv(cameraPositionUniform, 1, glm::value_ptr(cameraPosition));
    }

    //Activate Textures
    void ShaderData::ApplyTextureUniform(GLuint texture, int index) const {
        glActiveTexture(GL_TEXTURE0);
        glUniform1i(textureUniforms.at(index), 0);
        glBindTexture(GL_TEXTURE_2D, texture);
    }
}// core