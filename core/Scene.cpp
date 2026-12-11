//
// Created by edewa on 11/12/2026.
//

#include "Scene.h"

namespace core {
    Scene::Scene() {
        printf("initialized empty scene\n");
    }
    Scene::Scene(std::vector<SceneObject*> sceneObjects, std::vector<Light*> lights) {
        this->sceneObjects = sceneObjects;
        this->lights = lights;
    }
    Scene::~Scene()
    {
        this->sceneObjects.clear();
        this->lights.clear();
    }
} // core