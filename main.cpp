
#include "ObjectsDir.h"
#include "GLManager.h"
#include "Camera.h"
#include "Light.h"

#include <unistd.h>
#define CALL_TIME usleep(5000)

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

Camera camera(0.6f,0.03f); //sens,speed
Light light(glm::vec3(1.0f,0.98f,0.95f),0.0f,2.0f,0.01f,0.005f); //color,startAngle,radius,speed,increaseSpeed

bool blockKeyChangeMove = false;
bool allowLoopMove = true;
bool blockKeyAllowLoop = false;

int main()
{
    ObjectsDir objDir;
    objDir.GenerateFilesWithNormals();

    GLManager glManager(800,600); //width,height

    if(!objDir.InicializeObjects()) return 0;
    if(!glManager.Inicialize()) return 0;

    glfwSetFramebufferSizeCallback(glManager.window, framebuffer_size_callback);
    glManager.InicializeGlew();

    objDir.LoadShaders();
    objDir.LoadObjects(&glManager);
    objDir.LoadObjectsTextures(&glManager);

    while (!glManager.GetGlfwWindowShouldClose())
    {
        processInput(glManager.window);
        if(allowLoopMove) light.Operation(LightOperation::FORWARD_);
        objDir.Display(camera,light,glManager);
        CALL_TIME;
    }

    glManager.FinishGLManager(9,&objDir.VAObase,&objDir.VAOdoor,&objDir.VAOchimney,&objDir.VAOfance,&objDir.VAOground,&objDir.VAOroof,&objDir.VAOtreeLeafs,&objDir.VAOtreeTrunk,&objDir.VAOwindows);

    return 0;
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
    //Translate
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.Operation(CameraOperations::FRONT_);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.Operation(CameraOperations::BACK_);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.Operation(CameraOperations::LEFT_);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.Operation(CameraOperations::RIGHT_);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera.Operation(CameraOperations::UP_);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera.Operation(CameraOperations::DOWN_);
    //Rotate
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camera.Operation(CameraOperations::LOOK_UP);
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camera.Operation(CameraOperations::LOOK_DOWN);
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) camera.Operation(CameraOperations::LOOK_LEFT);
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camera.Operation(CameraOperations::LOOK_RIGHT);
    //Zoom
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) camera.Operation(CameraOperations::ZOOM_IN);
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) camera.Operation(CameraOperations::ZOOM_OUT);
    //Reset
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){ camera.Operation(CameraOperations::RESET_); light.Operation(LightOperation::RESET_LIGHT);}
    //LightMovment
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS && !allowLoopMove) light.Operation(LightOperation::FORWARD_);
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS && !allowLoopMove) light.Operation(LightOperation::BACKWARD_);
    //ChangeMovmentType
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS && !blockKeyChangeMove){blockKeyChangeMove = true; light.Operation(LightOperation::CHANGE_MOVMENT);}
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_RELEASE && blockKeyChangeMove) blockKeyChangeMove = false;
    //Turn on or off loop movment on light
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS && !blockKeyAllowLoop){ blockKeyAllowLoop = true; allowLoopMove = !allowLoopMove;}
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_RELEASE && blockKeyAllowLoop) blockKeyAllowLoop = false;
    //LightColor
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) light.Operation(LightOperation::INCREASE_LIGHT_COLOR);
    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) light.Operation(LightOperation::DECREASE_LIGHT_COLOR);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
