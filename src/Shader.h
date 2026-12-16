//
// Created by Beyshin on 16.12.2026.
//

#ifndef SHADER_H
#define SHADER_H
#include <string>
#include <unordered_map>

#include "glm/fwd.hpp"


class Shader
{
private:
    unsigned int m_id;
    std::unordered_map<std::string, int> m_uniforms;

public:
    Shader(const char* vertex_path, const char* fragment_path);
    ~Shader();

    void setInt(const std::string& name, int value);
    void setFloat(const std::string& name, float value);
    void setMat4(const std::string& name, glm::mat4 value);
    void setVec3(const std::string& name, glm::vec3 value);
    void setVec4(const std::string& name, glm::vec4 value);

    int getUniformLocation(const std::string& name);

    void bind() const;
    void unbind() const;
};


#endif //SHADER_H
