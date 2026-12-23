#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "Camera.h"
#include "EBO.h"
#include "Mesh.h"
#include "MeshFactory.h"
#include "Shader.h"
#include "Transform.h"
#include "VAO.h"
#include "glm/gtc/type_ptr.inl"
#include "Texture.h"

#define WIDTH 800
#define HEIGHT 600

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL Example", NULL, NULL);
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
    {
        const Mesh triangle = MeshFactory::createTriangle();
        const Mesh quad = MeshFactory::createQuad();
        const Mesh cube = MeshFactory::createCube();


        //Shader testShader("../src/shaders/test.vert", "../src/shaders/test.frag");
        Shader textureShader("../src/shaders/texShader.vert", "../src/shaders/texShader.frag");
        Texture texture("../src/textures/container.jpg");
        Camera camera{};

        glm::mat4 projectionMatrix = camera.getProjectionMatrix(static_cast<float>(WIDTH)/static_cast<float>(HEIGHT));

        while (!glfwWindowShouldClose(window))
        {
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            {
                camera.move(0.0f, 0.0f, 0.1f);
            }
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            {
                camera.move(0.0f, 0.0f, -0.1f);
            }
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            {
                camera.move(-0.1f, 0.0f, 0.0f);
            }
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            {
                camera.move(0.1f, 0.0f, 0.0f);
            }
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            {
                camera.move(0.0f, 0.1f, 0.0f);
            }
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            {
                camera.move(0.0f, -0.1f, 0.0f);
            }
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
            {
                camera.rotate(-1.0f, 0.0f);
            }
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
            {
                camera.rotate(1.0f, 0.0f);
            }

            glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            textureShader.bind();

            glm::mat4 viewMatrix = camera.getViewMatrix();
            textureShader.setMat4("uView", viewMatrix);
            textureShader.setMat4("uProjection", projectionMatrix);

            float angle = static_cast<float>(glfwGetTime()) * 45.0f;

            auto cubeTransform = Transform({0.0f, 0.0f, 0.0f}, {angle, angle, 0.0f}, {0.5f, 0.5f, 0.5f});
            textureShader.setMat4("uModel", cubeTransform.getModelMatrix());
            cube.draw();

            auto triangleTransform = Transform({0.0f, 0.75f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.5f, 0.5f, 0.5f});
            textureShader.setMat4("uModel", triangleTransform.getModelMatrix());
            triangle.draw();

            //quad.draw();

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
    glfwTerminate();

    return 0;
}
