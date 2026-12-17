//
// Created by Beyshin on 16.12.2026.
//

#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <glad/glad.h>

#include "glm/gtc/type_ptr.hpp"

namespace
{
    std::string readFile(const std::string& filepath)
    {
        std::ifstream file(filepath);
        if (!file.is_open())
        {
            std::cerr << "Failed to open file " << filepath << std::endl;
            return "";
        }

        std::stringstream buf;
        buf << file.rdbuf();
        return buf.str();
    }

    bool checkShaderCompile(const unsigned int id, const std::string& type)
    {
        int success;
        char infoLog[512];

        if (type == "program")
        {
            glGetProgramiv(id, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(id, 512, nullptr, infoLog);
                std::cerr << "[SHADER LINK ERROR] Error when linking shaders to program. [LOGS]:" << infoLog  << std::endl;
                return false;
            }
        }else
        {
            glGetShaderiv(id, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(id, 512, nullptr, infoLog);
                std::cerr << "[SHADER COMPILE ERROR] Error when compiling shaders. [LOGS]: " << infoLog  << std::endl;
                return false;
            }
        }

        return true;
    }
}

Shader::Shader(const char* vertex_path, const char* fragment_path)
{
    const std::string vertex_code = readFile(vertex_path);
    const std::string fragment_code = readFile(fragment_path);

    if (vertex_code.empty() || fragment_code.empty())
    {
        std::cerr << "Failed to load shaders" << std::endl;
        return;
    }

    auto vert_src = vertex_code.c_str();
    auto frag_src = fragment_code.c_str();

    auto vs = glCreateShader(GL_VERTEX_SHADER);
    auto fs = glCreateShader(GL_FRAGMENT_SHADER);

    m_id = glCreateProgram();

    glShaderSource(vs, 1, &vert_src, nullptr);
    glCompileShader(vs);

    glShaderSource(fs, 1, &frag_src, nullptr);
    glCompileShader(fs);

    if (!checkShaderCompile(vs, "shader") || !checkShaderCompile(fs, "shader"))
    {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return;
    }

    glAttachShader(m_id, vs);
    glAttachShader(m_id, fs);

    glLinkProgram(m_id);

    if (!checkShaderCompile(m_id, "program"))
    {
        glDeleteProgram(m_id);
        m_id = 0;
    }else
    {
        glDetachShader(m_id, vs);
        glDetachShader(m_id, fs);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
}

Shader::~Shader()
{
    if (m_id != 0)
    {
        std::cout << "Destroying shader with ID: " << m_id << std::endl;
        glDeleteProgram(m_id);
    }
}

void Shader::setInt(const std::string& name, int value)
{
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setFloat(const std::string& name, float value)
{
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setMat4(const std::string& name, glm::mat4 value)
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setVec3(const std::string& name, glm::vec3 value)
{
    glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::setVec4(const std::string& name, glm::vec4 value)
{
    glUniform4fv(getUniformLocation(name), 1, glm::value_ptr(value));
}

int Shader::getUniformLocation(const std::string& name)
{
    if (auto it = m_uniforms.find(name); it != m_uniforms.end())
    {
        //found uniform in cache
        return it->second;
    }

    const int loc = glGetUniformLocation(m_id, name.c_str());
    if (loc == -1)
    {
        //uniform not found
        std::cerr << "Failed to get uniform location: " << name << std::endl;
    }

    m_uniforms[name] = loc;
    return loc;
}

void Shader::bind() const
{
    glUseProgram(m_id);
}

void Shader::unbind() const
{
    glUseProgram(0);
}
