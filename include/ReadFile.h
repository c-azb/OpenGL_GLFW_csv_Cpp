#ifndef READFILE_H
#define READFILE_H

#include <iostream>
#include <fstream>
#include <algorithm>
#include <sstream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define VERTEX_SIZE 11
#define PER_LINE_COUNT 8

using namespace std;

class ReadFile
{
    public:
        static pair<float*,int> GetFileContent(string filePath);
        static void CreateFileWithNormals(string filePath,string saveName);

    protected:

    private:
        static glm::vec3 GetNormalVec(glm::vec3 v0,glm::vec3 v1,glm::vec3 v2);
};

#endif // READFILE_H
