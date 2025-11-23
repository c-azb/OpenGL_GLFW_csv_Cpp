#include "Material.h"

Material::~Material(){}
Material::Material(){}

void Material::CreateMaterial(glm::vec3 ambientSet,glm::vec3 diffuseSet,glm::vec3 specularSet,float shininessSet,float diffuseInfluenceSet,float ambientInfluenceSet)
{
    ambient = ambientSet;
    diffuse = diffuseSet;
    specular = specularSet;
    shininess = shininessSet;
    diffuseInfluence = diffuseInfluenceSet;
    ambientInfluence = ambientInfluenceSet;
}
