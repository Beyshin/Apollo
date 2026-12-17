//
// Created by Beyshin on 17.12.2026.
//

#ifndef CAMERA_H
#define CAMERA_H

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>


class Camera {
    public:
        explicit Camera(glm::vec3 position = {0.0f, 0.0f, 3.0f}, glm::vec3 direction = {0.0f, 0.0f, -1.0f}, glm::vec3 worldUp = {0.0f, 1.0f, 0.0f});

        [[nodiscard]] glm::mat4 getViewMatrix() const;
        [[nodiscard]] glm::mat4 getProjectionMatrix(float aspectRatio) const;

        void setFov(float fovDeg);
        void move(float right, float up, float forward);
        void rotate(float dyaw, float dpitch);

    private:
        glm::vec3 m_position;
        glm::vec3 m_direction;
        glm::vec3 m_right{};
        glm::vec3 m_up{};
        glm::vec3 m_worldUp;

        float m_fov = 45.0f;
        float m_near = 0.1f;
        float m_far = 100.0f;

        float m_yaw = -90.0f;
        float m_pitch = 0.0f;

};



#endif //CAMERA_H
