//
// Created by Beyshin on 08.12.2026.
//

#ifndef VBO_H
#define VBO_H

#include <cstddef>


class VBO {
  public:
    VBO(const void* data, std::size_t size);
    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    VBO(VBO&&) noexcept;
    VBO& operator=(VBO&& other) noexcept;

    void bind() const;
    void unbind() const;

  private:
     unsigned int m_id = 0;

};



#endif //VBO_H
