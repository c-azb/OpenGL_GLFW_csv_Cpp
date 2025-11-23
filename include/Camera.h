#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

enum CameraOperations
{
    FRONT_,RIGHT_,LEFT_,BACK_,UP_,DOWN_,LOOK_UP,LOOK_DOWN,LOOK_RIGHT,LOOK_LEFT,ZOOM_IN,ZOOM_OUT,RESET_
};

class Camera
{
    public:
        Camera(float sensitivitySet,float cameraSpeedSet);
        virtual ~Camera();
        void Operation(CameraOperations co);
        glm::vec3 cameraPos;
        glm::vec3 cameraFront;
        glm::vec3 cameraUp;
        float zoom;
        void viraCamera(float x, float y);

    protected:

    private:
        void reset();
        void zoomControl(float z);

        float sensitivity;
        float cameraSpeed;
        float yaw;
        float pitch;

};

#endif // CAMERA_H
