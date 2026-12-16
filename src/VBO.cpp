//
// Created by Beyshin on 08.12.2026.
//

#include <iostream>
#include "VBO.h"

#include <glad/glad.h>

VBO::VBO(const void* data, std::size_t size)
{
    glGenBuffers(1, &m_id);
    glBindBuffer(GL_ARRAY_BUFFER, m_id);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

VBO::~VBO()
{
    if (m_id != 0)
    {
        glDeleteBuffers(1, &m_id);
        std::cout << "VBO with ID: " << m_id << " deleted" << std::endl;
    }
}

VBO::VBO(VBO&& other) noexcept : m_id(other.m_id)
{
    other.m_id = 0;
}

VBO& VBO::operator=(VBO&& other) noexcept
{
    if (this != &other)
    {
        if (m_id != 0)
        {
            glDeleteBuffers(1, &m_id);
        }

        m_id = other.m_id;
        other.m_id = 0;
    }

    return *this;
}


void VBO::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, m_id);
}

void VBO::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
