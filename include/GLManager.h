#ifndef GLMANAGER_H
#define GLMANAGER_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <stb_image.h>

#include <cstdarg>
#include <cctype>

#include "shader_m.h"
#include "Camera.h"
#include "Light.h"
#include "Material.h"

#define POS_LENGTH 3
#define COLOR_LENGTH 3
#define TEXTURE_LENGTH 2
#define NORMAL_LENGTH 3


using namespace std;

class GLManager
{
    public:
        GLManager(unsigned int width,unsigned int height);
        virtual ~GLManager();

        bool Inicialize();
        void InicializeGlew();
        int GetGlfwWindowShouldClose();
        unsigned int LoadTexture(const char* dir);
        void Clear();
        void SwapBuffPollEvents();
        void FinishGLManager(int vertexCount,unsigned int* arg, ...);

        unsigned int AddObject(pair<float*,int> obj,int vertexSize);

        void DrawObject(Shader shader,Camera camera,Light light,unsigned int VAO,int indexCount,unsigned int texture,Material material);

        GLFWwindow* window;

        unsigned int SCR_WIDTH;
        unsigned int SCR_HEIGHT;
        unsigned int VBO;

    protected:

    private:

};

#endif // GLMANAGER_H
