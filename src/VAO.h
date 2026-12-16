//
// Created by Beyshin on 08.12.2026.
//

#ifndef VAO_H
#define VAO_H

#include "VBO.h"

class VAO
{
public:
    VAO();
    ~VAO();

    VAO(const VAO&) = delete;
    VAO& operator=(const VAO&) = delete;

    VAO(VAO&&) noexcept;
    VAO& operator=(VAO&&) noexcept;

    void link_attrib(const VBO& vbo, unsigned int layout, int num_components, int stride, std::size_t offset) const;

    void bind() const;
    void unbind() const;

private:
    unsigned int m_id;
};


#endif //VAO_H
