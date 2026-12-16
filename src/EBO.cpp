//
// Created by Beyshin on 08.12.2026.
//

#include "EBO.h"

#include <iostream>
#include <ostream>
#include <glad/glad.h>

EBO::EBO(const unsigned int* indices, std::size_t count) : m_count(count)
{
    glGenBuffers(1, &m_id);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), indices, GL_STATIC_DRAW);
}

EBO::~EBO()
{
    if (m_id != 0)
    {
        glDeleteBuffers(1, &m_id);
        std::cout << "EBO with ID: " << m_id << " destroyed." << std::endl;
    }
}

EBO::EBO(EBO&& other) noexcept : m_id(other.m_id), m_count(other.m_count)
{
    other.m_id = 0;
    other.m_count = 0;
}

EBO& EBO::operator=(EBO&& other) noexcept
{
    if (this != &other)
    {
        if (m_id != 0)
        {
            glDeleteBuffers(1, &m_id);
        }
        m_id = other.m_id;
        m_count = other.m_count;
        other.m_id = 0;
        other.m_count = 0;
    }
    return *this;
}

void EBO::bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_id);
}

void EBO::unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
