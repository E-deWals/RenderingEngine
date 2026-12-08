//
// Created by edewa on 20/11/2026.
//

#ifndef RAWENGINE_SHADERPROGRAM_H
#define RAWENGINE_SHADERPROGRAM_H
#include "imgui_impl_opengl3_loader.h"

namespace core {
    class ShaderProgram
    {
        public:
        unsigned int shaderPogram;
        ShaderProgram(GLuint vertexShader, GLuint fragmentShader);
    };
} // core

#endif //RAWENGINE_SHADERPROGRAM_H
