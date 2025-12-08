#include "renderer.h"
#include "texture.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <ranges>

Renderer::Renderer(int width, int height)
{
    std::cout << "Renderer constructor called.\n";
    initialize(width, height);
}

Renderer::~Renderer()
{
    std::cout << "Renderer destructor called, cleaning up OpenGL resources.\n";
    for (const auto& program : shader_programs | std::views::values)
    {
        glDeleteProgram(program);
    }
}

void Renderer::initialize(int width, int height)
{
    // GLAD init
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";

    // Load shader
    unsigned int color_shader = Shader::createShaderProgram(
          "../src/utils/shaders/basic.vert",
        "../src/utils/shaders/basic.frag");
    unsigned int background_shader =Shader::createShaderProgram(
          "../src/utils/shaders/basic.vert",
        "../src/utils/shaders/background.frag");
    unsigned int texture_shader = Shader::createShaderProgram(
          "../src/utils/shaders/basic.vert",
        "../src/utils/shaders/texture.frag");

    shader_programs[ShaderType::Background] = background_shader;
    shader_programs[ShaderType::Color] = color_shader;
    shader_programs[ShaderType::Texture] = texture_shader;



    aspect = static_cast<float>(width) / static_cast<float>(height);
}

void Renderer::clear()
{
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::draw(const Mesh &mesh, const glm::mat4& model, ShaderType shader_type, glm::vec4 color, bool wireframe_mode)
{
    const auto it = shader_programs.find(shader_type);
    if (it == shader_programs.end())
    {
        std::cerr << "Error: Shader program not found for the specified shader type.\n";
        return;
    }

    auto shader_program = it->second;
    glUseProgram(shader_program);
    // Set the model matrix uniform

    GLint loc = glGetUniformLocation(shader_program, "u_aspect");
    if (loc != -1)
    {
        glUniform1f(loc, aspect);
    }
    else
    {
        std::cout << "Warning: 'u_aspect' uniform not found in shader.\n";
    }

    // Set model matrix
    GLint modelLoc = glGetUniformLocation(shader_program, "u_model");
    if (modelLoc != -1)
    {
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    }
    else
    {
        std::cout << "Warning: 'u_model' uniform not found in shader.\n";
    }

    // Texture support
    if (mesh.has_texture())
        {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, mesh.get_texture_id());
        GLint texLoc = glGetUniformLocation(shader_program, "u_texture");
        if (texLoc != -1)
        {
            glUniform1i(texLoc, 0); // Texture unit 0
        }

    }
    else
    {
        // set color
        GLint colorLoc = glGetUniformLocation(shader_program, "u_color");
        if (colorLoc != -1)
        {
            glUniform4fv(colorLoc, 1, glm::value_ptr(color));
        }
    }

    if (wireframe_mode)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        mesh.draw();
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    else
    {
        mesh.draw();
    }
}
