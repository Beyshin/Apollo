#pragma once

#ifndef MESH_H
#define MESH_H

#include "VBO.h"
#include "VAO.h"
#include "EBO.h"
#include <glm/glm.hpp>
#include <vector>

struct Vertex{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

class Mesh {
    private:
      VAO m_vao;
      VBO m_vbo;
      EBO m_ebo;
    public:
      Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);

      void draw() const;
};

#endif //MESH_H