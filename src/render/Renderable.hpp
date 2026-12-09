#pragma once

#include "render/Mesh.hpp"

struct Renderable {
    Mesh& mesh;
    glm::dmat4 model;
};