#include "GLManager.h"

GLManager::~GLManager(){}

GLManager::GLManager(unsigned int width,unsigned int height)
{
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
}

bool GLManager::Inicialize()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Visualizador OpenGL ", NULL, NULL);
    if (window == NULL)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window);

    return true;
}

void GLManager::InicializeGlew()
{
    if(glewInit()!=GLEW_OK) {
        cout << "Ocorreu um erro iniciando GLEW!" << endl;
    } else {
        cout << "GLEW OK!" << endl;
        cout << glGetString(GL_VERSION) << endl;
    }

    glEnable(GL_DEPTH_TEST);
}

int GLManager::GetGlfwWindowShouldClose()
{
    return glfwWindowShouldClose(window);
}

unsigned int GLManager::AddObject(pair<float*,int> obj,int vertexSize)
{
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float)*obj.second*vertexSize, obj.first, GL_STATIC_DRAW);

    // position
    glVertexAttribPointer(0, POS_LENGTH, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //color
    glVertexAttribPointer(1, COLOR_LENGTH, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void*)(POS_LENGTH * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texture
    glVertexAttribPointer(2, TEXTURE_LENGTH, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void*)((COLOR_LENGTH + POS_LENGTH) * sizeof(float)));
    glEnableVertexAttribArray(2);
    // normal
    glVertexAttribPointer(3, NORMAL_LENGTH, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void*)((COLOR_LENGTH + POS_LENGTH + TEXTURE_LENGTH) * sizeof(float)));
    glEnableVertexAttribArray(3);

    cout << "Vertexes " << VAO << " Loaded." << endl;

    return VAO;
}

unsigned int GLManager::LoadTexture(const char* dir)
{
    unsigned int texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(dir, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        cout << "Texture: " << dir << " Loaded." <<endl;
    }
    else
        cout << "Failed to load texture" << endl;

    stbi_image_free(data);

    return texture;
}

void GLManager::DrawObject(Shader shader,Camera camera,Light light,unsigned int VAO,int indexCount,unsigned int texture,Material material)
{
    glBindTexture(GL_TEXTURE_2D, texture);

    shader.use();

    glm::vec3 diffuseColor = light.lightColor   * glm::vec3(material.diffuseInfluence); // decrease the influence
    glm::vec3 ambientColor = diffuseColor * glm::vec3(material.ambientInfluence); // low influence

    shader.setVec3("light.ambient", ambientColor);
    shader.setVec3("light.diffuse", diffuseColor);
    shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
    shader.setVec3("light.position", light.lightPos);

    shader.setVec3("material.ambient", material.ambient);
    shader.setVec3("material.diffuse", material.diffuse);
    shader.setVec3("material.specular", material.specular);
    shader.setFloat("material.shininess", material.shininess);

    shader.setVec3("viewPos",camera.cameraPos);

    glm::mat4 model         = glm::mat4(1.0f);
    glm::mat4 view          = glm::mat4(1.0f);
    glm::mat4 projection    = glm::mat4(1.0f);

    model = glm::rotate(model, 0.3f, glm::vec3(0.0f, -0.5f, 0.0f));

    view  = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

    camera.viraCamera(0.0f, 0.0f);

    view = glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, camera.cameraUp);

    projection = glm::perspective(glm::radians(camera.zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

    unsigned int modelLoc = glGetUniformLocation(shader.ID, "model");
    unsigned int viewLoc  = glGetUniformLocation(shader.ID, "view");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);

    shader.setMat4("projection", projection);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, indexCount);

}

void GLManager::Clear()
{
    glClearColor(0.0f, 0.0f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GLManager::SwapBuffPollEvents()
{
    glfwSwapBuffers(window);
    glfwPollEvents();
}

void GLManager::FinishGLManager(int vertexCount,unsigned int* arg, ...)
{
    va_list arguments;
    int i =0;
    for (va_start(arguments, arg); arg != NULL && i < vertexCount; arg = va_arg(arguments, unsigned int* ),i++) {
        cout << "Deleting vertexes: " << *arg << endl;
        glDeleteVertexArrays(1,arg);
    }

    va_end(arguments);

    glDeleteBuffers(1, &VBO);
    glfwTerminate();
}
