//
// Created by edewa on 11/12/2026.
//

#include "SceneObject.h"

namespace core {
    SceneObject::SceneObject(Model* model, ShaderData* shaderData, std::vector<GLuint> textures) {
        this->model = model;
        this->shaderData = shaderData;
        this->textures = textures;

    }

    SceneObject::~SceneObject() {
        textures.clear();
    }
} // core