#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

using namespace std;

enum LightOperation
{
    FORWARD_,BACKWARD_,CHANGE_MOVMENT,RESET_LIGHT,INCREASE_LIGHT_COLOR,DECREASE_LIGHT_COLOR
};

enum MovmentType{
    MOV_FRONT_BACK,MOV_ORBITAL
};


class Light
{
    public:
        Light(glm::vec3 lighColorSet,float startAngleSet,float radiusSet,float lightSpeedSet,float increaseSpeed);
        virtual ~Light();
        glm::vec3 lightPos;
        glm::vec3 lightColor;
        void Operation(LightOperation lo);

    protected:

    private:
        void Reset();
        void Movment(float increment);
        void ChangeMovment();

        void SetLightPosTop();
        void SetLightPosOrbit();
        float radius;
        float lightSpeed;
        float angle;
        float startAngle;
        float increaseSpeed;
        glm::vec3 defaultColor;
        MovmentType currentMovment;

};

#endif // LIGHT_H
