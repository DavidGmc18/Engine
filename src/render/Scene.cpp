#include "Scene.hpp"
#include "render/Renderable.hpp"

usize Scene::add(const Renderable* object) {
    objects.emplace_back(next_id, object);
    return next_id++;
}

void Scene::remove(usize id) {
    for (usize i = 0; i < objects.size(); i++) {
        if (objects[i].id != id) continue;
        objects[i] = objects.back();
        objects.pop_back();
        return;
    }
}

const std::vector<Scene::Object>& Scene::get_objects() const {
    return objects;
}