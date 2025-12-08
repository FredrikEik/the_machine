#pragma once
#include <vector>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include "symbols.h"

struct Mesh; // forward declaration

/* Geometry data structure to hold vertices and indices */
struct GeometryData
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> texcoords;
    float width{};
    float height{};
};

struct SlotCell
{
    bool should_pulse{};
    std::unique_ptr<Mesh> mesh;
    std::shared_ptr<Symbol> symbol{};
    glm::mat4 model_matrix{1.0f};
};