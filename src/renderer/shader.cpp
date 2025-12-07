#include "shader.h"
#include <glad/glad.h>
#include <fstream>
#include <iostream>

unsigned int Shader::createShaderProgram(const char* vertexPath, const char* fragmentPath)
{
    auto loadFile = [](const char* path) -> std::string {
        std::ifstream file(path);
        if (!file) {
            std::cerr << "Failed to open shader file: " << path << std::endl;
            return "";
        }
        return std::string((std::istreambuf_iterator(file)),
                           std::istreambuf_iterator<char>());
    };

    std::string vsrc = loadFile(vertexPath);
    std::string fsrc = loadFile(fragmentPath);
    const char* v = vsrc.c_str();
    const char* f = fsrc.c_str();

    unsigned int vertext_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertext_shader, 1, &v, nullptr);
    glCompileShader(vertext_shader);

    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &f, nullptr);
    glCompileShader(fragment_shader);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertext_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);

    glDeleteShader(vertext_shader);
    glDeleteShader(fragment_shader);

    return program;
}
