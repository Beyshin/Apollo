#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "EBO.h"
#include "Mesh.h"
#include "MeshFactory.h"
#include "Transform.h"
#include "VAO.h"
#include "glm/gtc/type_ptr.inl"

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Example", NULL, NULL);
    if (!window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);


    auto vertexShaderSource = R"(#version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    uniform mat4 uModel;

    out vec3 vNormal;

    void main() {
        vNormal = mat3(transpose(inverse(uModel))) * aNormal;
        gl_Position = uModel * vec4(aPos, 1.0);
    })";

    auto fragmentShaderSource = R"(#version 330 core
    in vec3 vNormal;
    out vec4 FragColor;
    uniform vec4 uColor;
    void main() {
        FragColor = vec4(normalize(vNormal) * 0.5 + 0.5, 1.0);
    })";




    const Mesh triangle = MeshFactory::createTriangle();
    const Mesh quad = MeshFactory::createQuad();
    const Mesh cube = MeshFactory::createCube();

    Transform t({{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.5f, 0.5f}});

    unsigned int vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexShaderSource, NULL);
    glCompileShader(vs);

    unsigned int fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentShaderSource, NULL);
    glCompileShader(fs);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cout << "SHADER ERROR:\n" << infoLog << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(program);
        int colorLoc = glGetUniformLocation(program, "uColor");
        int modelLoc = glGetUniformLocation(program, "uModel");
        glUniform4f(colorLoc, 1.0f, 0.0f, 0.0f, 1.0f);


        float angle = static_cast<float>(glfwGetTime()) * 45.0f;

        auto cubeTransform = Transform({0.0f, 0.0f, 0.0f}, {angle, angle, 0.0f}, {0.5f, 0.5f, 0.5f});
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(cubeTransform.getModelMatrix()));
        cube.draw();

        auto triangleTransform = Transform({0.0f, 0.75f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.5f, 0.5f});
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(triangleTransform.getModelMatrix()));
        triangle.draw();

        //quad.draw();


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}
