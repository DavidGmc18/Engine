#pragma once

#include "Renderable.hpp"
#include <vector>

class Scene {
public:
    struct Object {
        usize id;
        const Renderable* renderable;
    };

private:
    std::vector<Object> objects;
    usize next_id = 0;

public:
    usize add(const Renderable* object);
    void remove(usize id);
    const std::vector<Object>& get_objects() const;
};