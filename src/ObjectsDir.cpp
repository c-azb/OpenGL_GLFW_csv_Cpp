#include "ObjectsDir.h"

ObjectsDir::ObjectsDir() {}
ObjectsDir::~ObjectsDir(){}

bool ObjectsDir::InicializeObjects()
{
    chimney = ReadFile::GetFileContent(objDir + chimneyDir);
    door = ReadFile::GetFileContent(objDir + doorDir);
    fance = ReadFile::GetFileContent(objDir + fanceDir);
    ground = ReadFile::GetFileContent(objDir + groundDir);
    houseBase = ReadFile::GetFileContent(objDir + houseBaseDir);
    roof = ReadFile::GetFileContent(objDir + roofDir);
    treeLeafs = ReadFile::GetFileContent(objDir + treeLeafsDir);
    treeTrunk = ReadFile::GetFileContent(objDir + treeTrunkDir);
    windows = ReadFile::GetFileContent(objDir + windowsDir);

    return CheckError();
}

bool ObjectsDir::CheckError()
{
    if(chimney.second == -1 || door.second == -1 || fance.second == -1 ||ground.second == -1 ||
       houseBase.second == -1 ||roof.second == -1 ||treeLeafs.second == -1 ||treeTrunk.second == -1 ||windows.second == -1)
       return false;

    return true;
}

void ObjectsDir::LoadObjects(GLManager *glManager)
{
    VAObase = glManager->AddObject(houseBase,VERTEX_SIZE);
    VAOdoor = glManager->AddObject(door,VERTEX_SIZE);
    VAOchimney = glManager->AddObject(chimney,VERTEX_SIZE);
    VAOfance = glManager->AddObject(fance,VERTEX_SIZE);
    VAOground = glManager->AddObject(ground,VERTEX_SIZE);
    VAOroof = glManager->AddObject(roof,VERTEX_SIZE);
    VAOtreeLeafs = glManager->AddObject(treeLeafs,VERTEX_SIZE);
    VAOtreeTrunk = glManager->AddObject(treeTrunk,VERTEX_SIZE);
    VAOwindows = glManager->AddObject(windows,VERTEX_SIZE);

    ClearObjectsDir();
}


void ObjectsDir::LoadObjectsTextures(GLManager *glManager)
{
    brickTexture = glManager->LoadTexture(brickTxt);
    groundTexture = glManager->LoadTexture(groundTxt);
    roofTexture = glManager->LoadTexture(roofTxt);
    woodTexture = glManager->LoadTexture(woodTex);
    woodTextureTiles = glManager->LoadTexture(woodTexTiles);
    brickTexture2 = glManager->LoadTexture(brickTxt2);
    grassTexture = glManager->LoadTexture(grassTxt);
}

void ObjectsDir::GenerateFilesWithNormals()
{
    ReadFile::CreateFileWithNormals(createObjDir + chimneyDir,objDir + chimneyDir);
    ReadFile::CreateFileWithNormals(createObjDir + doorDir,objDir + doorDir);
    ReadFile::CreateFileWithNormals(createObjDir + fanceDir,objDir + fanceDir);
    ReadFile::CreateFileWithNormals(createObjDir + groundDir,objDir + groundDir);
    ReadFile::CreateFileWithNormals(createObjDir + houseBaseDir,objDir + houseBaseDir);
    ReadFile::CreateFileWithNormals(createObjDir + roofDir,objDir + roofDir);
    ReadFile::CreateFileWithNormals(createObjDir + treeLeafsDir,objDir + treeLeafsDir);
    ReadFile::CreateFileWithNormals(createObjDir + treeTrunkDir,objDir + treeTrunkDir);
    ReadFile::CreateFileWithNormals(createObjDir + windowsDir,objDir + windowsDir);
}

void ObjectsDir::LoadShaders()
{
    shader.CreateShader(vertexShader,fragmentShader);

    //ambientSet,diffuseSet,specularSet,shininessSet,diffuseInfluenceSet,ambientInfluenceSet
    woodMaterial.CreateMaterial(glm::vec3(0.9f, 0.75f, 0.45f),glm::vec3(1.0f, 0.85f, 0.55f),glm::vec3(0.3f,0.3f,0.3f),29.0f,0.5f,0.2f);
    grassMaterial.CreateMaterial(glm::vec3(0.9f,1.0f,0.9f),glm::vec3(0.8f,1.0f,0.8f),glm::vec3(0.4f,0.4f,0.4f),32.0f,0.65f,0.3f);
    soilMaterial.CreateMaterial(glm::vec3(1.0f,1.0f,0.9f),glm::vec3(1.0f,1.0f,0.9f),glm::vec3(0.1f,0.1f,0.1f),42.0f,0.6f,0.27f);
    brickMaterial.CreateMaterial(glm::vec3(0.9f,0.85f,0.85f),glm::vec3(1.0f, 0.95f, 0.95f),glm::vec3(0.6f,0.6f,0.6f),32.0f,0.7f,0.26f);
    roofMaterial.CreateMaterial(glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),glm::vec3(0.6f,0.6f,0.6f),42.0f,0.8f,0.5f);
    windowsMaterial.CreateMaterial(glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),glm::vec3(1.0f,1.0f,1.0f),42.0f,1.0f,1.0f);
}

void ObjectsDir::Display(Camera camera,Light light,GLManager glManager)
{
    glManager.Clear();
    glManager.DrawObject(shader,camera,light,VAObase,houseBase.second,brickTexture,brickMaterial);
    glManager.DrawObject(shader,camera,light,VAOdoor,door.second,woodTextureTiles,woodMaterial);
    glManager.DrawObject(shader,camera,light,VAOchimney,chimney.second,brickTexture,brickMaterial);
    glManager.DrawObject(shader,camera,light,VAOfance,fance.second,woodTexture,woodMaterial);
    glManager.DrawObject(shader,camera,light,VAOground,ground.second,groundTexture,soilMaterial);
    glManager.DrawObject(shader,camera,light,VAOroof,roof.second,roofTexture,roofMaterial);
    glManager.DrawObject(shader,camera,light,VAOwindows,windows.second,brickTexture2,windowsMaterial);
    glManager.DrawObject(shader,camera,light,VAOtreeTrunk,treeTrunk.second,woodTexture,woodMaterial);
    glManager.DrawObject(shader,camera,light,VAOtreeLeafs,treeLeafs.second,grassTexture,grassMaterial);
    glManager.SwapBuffPollEvents();
}

void ObjectsDir::ClearObjectsDir()
{
    delete chimney.first;
    delete door.first;
    delete fance.first;
    delete ground.first;
    delete houseBase.first;
    delete roof.first;
    delete treeLeafs.first;
    delete treeTrunk.first;
    delete windows.first;
}
