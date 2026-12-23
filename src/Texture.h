#pragma once

#include <glad/glad.h>

class Texture
{
    public:
        explicit Texture(const char* imagePath, GLint minFilter = GL_LINEAR_MIPMAP_LINEAR, GLint magFilter = GL_LINEAR, GLint wrap = GL_REPEAT);
        ~Texture() = default;

        void bind(unsigned int slot) const;
        void unbind() const;

        void setFilter(GLint minFilter, GLint magFilter);
        void setWrap(GLint wrap);

        [[nodiscard]] int getWidth() const;
        [[nodiscard]] int getHeight() const;

    private:
        unsigned int m_id;
        int m_width;
        int m_height;
   
};