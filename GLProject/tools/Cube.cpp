#pragma once
#include <glad/glad.h> 
#include <vector>
#include <glm/glm.hpp>
#include <learnopengl/shader_m.h>
#include <cmath>
#include <math.h>

class Cube {
public:
    std::vector<glm::vec3> vertices;
    glm::vec3 color;
    glm::mat4 model;
    GLuint VAO;

    Cube(float radius, int segments, glm::vec3 c) {
        color = c;
        model = glm::mat4(1.0f);

        for (int i = 0; i < segments; i++) {
            float angle = 2.0f * 3.14159f * i / segments;
            float x = cos(angle) * radius;
            float z = sin(angle) * radius;
            vertices.push_back(glm::vec3(x, 0.0f, z));
        }

        GLuint VBO;
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);
        glGenBuffers(1, &VBO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), &vertices[0], GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
        glEnableVertexAttribArray(0);
    }

    void draw(Shader& shader) {
        shader.setVec3("objectColor", color);
        shader.setMat4("model", model);
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINE_LOOP, 0, vertices.size());
    }
};