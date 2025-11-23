#ifndef OBJECTSDIR_H
#define OBJECTSDIR_H

#include <iostream>
#include "ReadFile.h"
#include "GLManager.h"
#include "shader_m.h"
#include "Material.h"
#include "Camera.h"
#include "Light.h"

using namespace std;

class ObjectsDir
{
    public:
        ObjectsDir();
        virtual ~ObjectsDir();

        bool InicializeObjects();
        void LoadObjects(GLManager *glManager);
        void LoadObjectsTextures(GLManager *glManager);
        void LoadShaders();
        void GenerateFilesWithNormals();
        void Display(Camera camera,Light light,GLManager glManager);

        pair<float*,int> chimney;
        pair<float*,int> door;
        pair<float*,int> fance;
        pair<float*,int> ground;
        pair<float*,int> houseBase;
        pair<float*,int> roof;
        pair<float*,int> treeLeafs;
        pair<float*,int> treeTrunk;
        pair<float*,int> windows;

        unsigned int VAObase;
        unsigned int VAOdoor;
        unsigned int VAOchimney;
        unsigned int VAOfance;
        unsigned int VAOground;
        unsigned int VAOroof;
        unsigned int VAOtreeLeafs;
        unsigned int VAOtreeTrunk;
        unsigned int VAOwindows;

        unsigned int brickTexture;
        unsigned int brickTexture2;
        unsigned int groundTexture;
        unsigned int roofTexture;
        unsigned int woodTexture;
        unsigned int woodTextureTiles;
        unsigned int grassTexture;

        Material woodMaterial;
        Material grassMaterial;
        Material soilMaterial;
        Material brickMaterial;
        Material roofMaterial;
        Material windowsMaterial;

        Shader shader;

    protected:

    private:
        bool CheckError();
        void ClearObjectsDir();

        const string objDir = "CSVFilesNormals/";  //save and read files with normals
        const string createObjDir = "CSVFiles/"; //read files to create normals

        string chimneyDir = "Chimney.csv";
        string doorDir = "Door.csv";
        string fanceDir = "Fance.csv";
        string groundDir = "Ground.csv";
        string houseBaseDir = "HouseBase.csv";
        string roofDir = "Roof.csv";
        string treeLeafsDir = "TreeLeafs.csv";
        string treeTrunkDir = "TreeTrunk.csv";
        string windowsDir = "Windows.csv";

        const char* brickTxt = "Textures/BrickTxt.jpg";
        const char* brickTxt2 = "Textures/Brick2Txt.jpg";
        const char* groundTxt = "Textures/GroundTxt.jpg";
        const char* roofTxt = "Textures/RoofTxt.jpg";
        const char* woodTex = "Textures/WoodTexture.jpg";
        const char* woodTexTiles = "Textures/WoodTiles.jpg";
        const char* grassTxt = "Textures/Grass.jpg";

        const char* vertexShader = "vertex.glsl";
        const char* fragmentShader = "fragment.glsl";
};



#endif // OBJECTSDIR_H
