#version 460 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 u_model;
uniform float u_aspect;

void main()
{
    vec4 localPos = vec4(aPos, 0.0, 1.0);
    vec4 worldPos = u_model * localPos;
    worldPos.x /= u_aspect; // correct for window aspect
    gl_Position = worldPos;
    TexCoord = aTexCoord;
}