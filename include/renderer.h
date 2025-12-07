#ifndef THE_MACHINE_RENDERER_H
#define THE_MACHINE_RENDERER_H

#include <unordered_map>

#include "mesh.h"
#include "shader.h"

class Renderer
{
public:
    Renderer(int width, int height);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void initialize(int width = 1920, int height = 1080);
    void clear();
    void draw(const Mesh& mesh, const glm::mat4& model, ShaderType shader_type, glm::vec4 color, bool wireframe_mode);

private:

    std::unordered_map<ShaderType, unsigned int> shader_programs;
    float aspect{};
};

#endif //THE_MACHINE_RENDERER_H