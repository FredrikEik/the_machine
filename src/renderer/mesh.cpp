#include "mesh.h"
#include <glad/glad.h>
#include "geometry.h"
#include <iostream>

Mesh::Mesh(GeometryData& geometry_data) : data(geometry_data)
{
    indexCount = geometry_data.indices.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, geometry_data.vertices.size() * sizeof(float),
                 geometry_data.vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, geometry_data.indices.size() * sizeof(unsigned int),
                 geometry_data.indices.data(), GL_STATIC_DRAW);

    // Position attribute: 2 floats per vertex
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Texture coordinate attribute: 2 floats per vertex
    unsigned int texVBO;
    glGenBuffers(1, &texVBO);
    glBindBuffer(GL_ARRAY_BUFFER, texVBO);
    glBufferData(GL_ARRAY_BUFFER, geometry_data.texcoords.size() * sizeof(float), geometry_data.texcoords.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
}

void Mesh::draw() const
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}


void Mesh::apply_size_to_vertices()
{
    // Recompute vertex positions based on current width/height
    data.vertices = {
        -data.width, -data.height,
         data.width, -data.height,
         data.width,  data.height,
        -data.width,  data.height
    };

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Update VBO data in-place (same vertex count/stride)
    glBufferSubData(GL_ARRAY_BUFFER,
                    0,
                    data.vertices.size() * sizeof(float),
                    data.vertices.data());

    glBindVertexArray(0);
}
