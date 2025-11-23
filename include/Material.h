#ifndef MATERIAL_H
#define MATERIAL_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


class Material
{
    public:
        Material();
        virtual ~Material();
        void CreateMaterial(glm::vec3 ambientSet,glm::vec3 diffuseSet,glm::vec3 specularSet,float shininessSet,float diffuseInfluenceSet,float ambientInfluenceSet);
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float shininess;
        float diffuseInfluence;
        float ambientInfluence;

    protected:

    private:
};

#endif // MATERIAL_H
