#include "camera.h"

#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

const float EPSILON = 0.000001f;  // For managing floating point precision
const float PI = 3.14159265358979323846f;
const float HALF_PI = PI / 2.f;

Camera::Camera() : _yaw(0), _pitch(0) {
}

glm::mat4 Camera::getView() const {
    // Spherical to cartesian conversion, like in star.vert
    const glm::vec3 DIRECTION(cos(_yaw) * cos(_pitch), sin(_pitch), sin(_yaw) * cos(_pitch));
    return glm::lookAt(glm::vec3(0.0, 0.0, 0.0), DIRECTION, glm::vec3(0.0, 1.0, 0.0));
}

float Camera::getYaw() const {
    return _yaw;
}

void Camera::setYaw(const float YAW) {
    _yaw = std::fmod(YAW, 2.f * PI);
}

float Camera::getPitch() const {
    return _pitch;
}

void Camera::setPitch(float pitch) {
    if (pitch >= HALF_PI) {
        pitch = HALF_PI - EPSILON;
    } else if (pitch <= -HALF_PI) {
        pitch = -HALF_PI + EPSILON;
    }

    _pitch = pitch;
}
