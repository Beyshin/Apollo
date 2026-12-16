#include "Mesh.h"

#include <glad/glad.h>
#include <cstddef>


Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) :
    m_vao(), m_vbo(vertices.data(), vertices.size() * sizeof(Vertex)), m_ebo(indices.data(), indices.size())
{
    m_vao.bind();
    m_ebo.bind();

    m_vao.link_attrib(m_vbo, 0, 3, sizeof(Vertex), offsetof(Vertex, position));
    m_vao.link_attrib(m_vbo, 1, 3, sizeof(Vertex), offsetof(Vertex, normal));
    m_vao.link_attrib(m_vbo, 2, 2, sizeof(Vertex), offsetof(Vertex, uv));


    m_vao.unbind();
    m_ebo.unbind();
}

void Mesh::draw() const
{
    m_vao.bind();
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_ebo.get_count()), GL_UNSIGNED_INT, nullptr);
}
