//
// Created by edewa on 11/12/2026.
//

#ifndef RAWENGINE_SCENE_H
#define RAWENGINE_SCENE_H

#include <vector>
#include "light.h"
#include "SceneObject.h"
namespace core {
    class Scene {
        public:
        std::vector<SceneObject*> sceneObjects;
        std::vector<Light*> lights;

        Scene();
        Scene(std::vector<SceneObject*> sceneObjects, std::vector<Light*> lights);

        ~Scene();
    };
} // core

#endif //RAWENGINE_SCENE_H
