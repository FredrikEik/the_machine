#ifndef THE_MACHINE_MESH_H
#define THE_MACHINE_MESH_H
#include "geometry.h"
#include "shader.h"

/* Mesh class to handle GPU buffers and rendering */

class Mesh
{
public:
    Mesh(GeometryData& geometry_data);
    ~Mesh();

    void draw() const;
    unsigned int get_index_count() const { return indexCount; }
    ShaderType get_shader_type() const { return shaderType; }
    void set_shader_type(ShaderType shaderType) { this->shaderType = shaderType; }

    // Set logical size stored in GeometryData (does not change GPU yet)
    void set_size(float width, float height);
    float get_width() const { return data.width; }
    float get_height() const { return data.height; }

    // Actively rescale the quad on the GPU based on the current width/height
    void apply_size_to_vertices();

    bool has_texture() const { return texture_id != 0; }
    unsigned int get_texture_id() const { return texture_id; }
    void set_texture_id(unsigned int id) { texture_id = id; }

private:
    unsigned int VAO, VBO, EBO;
    size_t indexCount;
    ShaderType shaderType{};
    GeometryData data;
    unsigned int texture_id = 0;
};

#endif //THE_MACHINE_MESH_H