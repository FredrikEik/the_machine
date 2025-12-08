#ifndef THE_MACHINE_SHADER_H
#define THE_MACHINE_SHADER_H

enum class ShaderType
{
    Color,
    Background,
    Texture
};

class Shader
{
public:
    static unsigned int createShaderProgram(const char* vertexPath, const char* fragmentPath);
};
#endif //THE_MACHINE_SHADER_H