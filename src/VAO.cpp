//
// Created by Beyshin on 08.12.2026.
//

#include "VAO.h"

#include <iostream>
#include <glad/glad.h>

VAO::VAO()
{
    glGenVertexArrays(1, &m_id);
}

VAO::~VAO()
{
    if (m_id != 0)
    {
        glDeleteVertexArrays(1, &m_id);
        std::cout << "VAO with ID: " << m_id << " destroyed. " << std::endl;
    }
}

VAO::VAO(VAO&& other) noexcept : m_id(other.m_id)
{
    other.m_id = 0;
}

VAO& VAO::operator=(VAO&& other) noexcept
{
    if (this != &other)
    {
        if (m_id != 0)
            glDeleteVertexArrays(1, &m_id);
        m_id = other.m_id;
        other.m_id = 0;
    }
    return *this;
}

void VAO::link_attrib(const VBO& vbo, unsigned int layout, int num_components, int stride, std::size_t offset) const
{
    vbo.bind();
    glVertexAttribPointer(layout, num_components, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offset));
    glEnableVertexAttribArray(layout);
    vbo.unbind();
}

void VAO::bind() const
{
    glBindVertexArray(m_id);
}

void VAO::unbind() const
{
    glBindVertexArray(0);
}
