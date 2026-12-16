//
// Created by Beyshin on 16.12.2026.
//

#ifndef TRANSFORM_H
#define TRANSFORM_H
#include "glm/fwd.hpp"
#include "glm/vec3.hpp"
#include <glm/gtc/matrix_transform.hpp>

struct Transform
{
    glm::vec3 translation;
    glm::vec3 rotation;
    glm::vec3 scale;

    glm::mat4 getModelMatrix() const
    {
        auto model = glm::mat4(1.0f);

        // translate -> rotate (x -> y -> z) -> scale
        model = glm::translate(model, translation);
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, scale);

        return model;

    }

};

#endif //TRANSFORM_H
