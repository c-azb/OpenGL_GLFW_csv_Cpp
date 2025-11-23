#include "Camera.h"

Camera::~Camera(){}

Camera::Camera(float sensitivitySet,float cameraSpeedSet)
{
    sensitivity = sensitivitySet;
    cameraSpeed = cameraSpeedSet;
    reset();
}


void Camera::reset()
{
    cameraPos   = glm::vec3(0.0f, 0.0f,  3.0f);
    cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);

    yaw = -90.0f;
    pitch = 0.0f;
    zoom = 45.0f;
}

void Camera::zoomControl(float z)
{
    zoom += z;
    if (zoom <1.0f)
        zoom = 1.0f;
    if (zoom> 100.0f)
        zoom = 100.0f;
}

void Camera::viraCamera(float x, float y)
{
    yaw   += x * sensitivity;
    pitch += y * sensitivity;

    if(pitch > 89.0f)
        pitch = 89.0f;
    if(pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}

void Camera::Operation(CameraOperations co)
{
    switch(co)
    {
    case CameraOperations::FRONT_:
        cameraPos += cameraSpeed * cameraFront;
        break;
    case CameraOperations::BACK_:
        cameraPos -= cameraSpeed * cameraFront;
        break;
    case CameraOperations::RIGHT_:
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        break;
    case CameraOperations::LEFT_:
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        break;
    case CameraOperations::UP_:
        cameraPos += glm::vec3(0.0f, 1.0f, 0.0f) * cameraSpeed;
        break;
    case CameraOperations::DOWN_:
        cameraPos += glm::vec3(0.0f, -1.0f, 0.0f) * cameraSpeed;
        break;
    case CameraOperations::LOOK_UP:
        viraCamera(0.0f,1.0f);
        break;
    case CameraOperations::LOOK_DOWN:
        viraCamera(0.0f,-1.0f);
        break;
    case CameraOperations::LOOK_RIGHT:
        viraCamera(1.0f,0.0f);
        break;
    case CameraOperations::LOOK_LEFT:
        viraCamera(-1.0f,0.0f);
        break;
    case CameraOperations::ZOOM_IN:
        zoomControl(1.0f);
        break;
    case CameraOperations::ZOOM_OUT:
        zoomControl(-1.0f);
        break;
    case CameraOperations::RESET_:
        reset();
        break;

    }


}


