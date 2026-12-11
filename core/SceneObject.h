//
// Created by edewa on 11/12/2026.
//

#ifndef RAWENGINE_SCENEOBJECT_H
#define RAWENGINE_SCENEOBJECT_H

#include "model.h"
#include "ShaderData.h"
namespace core {
    class SceneObject {
        public:
        Model* model;
        ShaderData* shaderData;
        std::vector<GLuint> textures;

        SceneObject (Model* model, ShaderData* shaderData, std::vector<GLuint> textures);
        ~SceneObject ();
    };
} // core

#endif //RAWENGINE_SCENEOBJECT_H
