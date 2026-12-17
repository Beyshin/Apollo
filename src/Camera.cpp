//
// Created by Beyshin on 17.12.2026.
//

#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>
#include <algorithm>

Camera::Camera(glm::vec3 position, glm::vec3 direction, glm::vec3 worldUp) : m_position(position), m_direction(glm::normalize(direction)), m_worldUp(glm::normalize(worldUp))
{
    m_right = glm::normalize(glm::cross(m_direction, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_direction));
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(m_position, m_position + m_direction , m_up);
}

glm::mat4 Camera::getProjectionMatrix(const float aspectRatio) const
{
    return glm::perspective(glm::radians(m_fov), aspectRatio, m_near, m_far);
}

void Camera::setFov(const float fovDeg)
{
    m_fov = fovDeg;
}

void Camera::move(float right, float up, float forward)
{
    m_position += m_right * right;
    m_position += m_worldUp * up;
    m_position += m_direction * forward;
}

void Camera::rotate(const float dyaw, const float dpitch)
{
    m_yaw += dyaw;
    m_pitch = std::clamp(m_pitch + dpitch, -89.0f, 89.0f);

    m_direction[0] = glm::cos(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));
    m_direction[1] = glm::sin(glm::radians(m_pitch));
    m_direction[2] = glm::sin(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));

    m_direction = glm::normalize(m_direction);

    m_right = glm::normalize(glm::cross(m_direction, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_direction));
}
