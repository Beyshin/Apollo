//
// Created by Beyshin on 08.12.2026.
//

#ifndef EBO_H
#define EBO_H
#include <cstddef>


class EBO
{
public:
    EBO(const unsigned int *indices, std::size_t count);
    ~EBO();

    EBO(const EBO&) = delete;
    EBO& operator=(const EBO&) = delete;

    EBO(EBO&&) noexcept;
    EBO& operator=(EBO&&) noexcept;

    unsigned int get_id() const { return m_id; }
    std::size_t get_count() const { return m_count; }

    void bind() const;
    void unbind() const;

private:
    unsigned int m_id;
    std::size_t m_count;
};


#endif //EBO_H
