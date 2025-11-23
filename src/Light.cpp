#include "Light.h"

Light::~Light(){}

Light::Light(glm::vec3 lighColorSet,float startAngleSet,float radiusSet,float lightSpeedSet,float increaseSpeedSet)
{
    lightSpeed = lightSpeedSet;
    radius = radiusSet;

    lightColor = lighColorSet;
    defaultColor = lighColorSet;

    startAngle = startAngleSet;

    increaseSpeed = increaseSpeedSet;

    currentMovment = MovmentType::MOV_FRONT_BACK;

    Reset();
}

void Light::Reset()
{
    lightColor = defaultColor;
    angle = glm::radians(startAngle);

    if(currentMovment == MovmentType::MOV_FRONT_BACK) SetLightPosTop();
    else if(currentMovment == MovmentType::MOV_ORBITAL) SetLightPosOrbit();
}

void Light::Operation(LightOperation lo)
{
    switch(lo)
    {
    case LightOperation::FORWARD_:
        Movment(1);
        break;
    case LightOperation::BACKWARD_:
        Movment(-1);
        break;
    case LightOperation::RESET_LIGHT:
        Reset();
        break;
    case LightOperation::INCREASE_LIGHT_COLOR:
        lightColor+=increaseSpeed;
        break;
    case LightOperation::DECREASE_LIGHT_COLOR:
        lightColor-=increaseSpeed;
        break;
    case LightOperation::CHANGE_MOVMENT:
        ChangeMovment();
        Reset();
        break;
    }
}

void Light::ChangeMovment()
{
    if(currentMovment == MovmentType::MOV_FRONT_BACK)
        currentMovment = MovmentType::MOV_ORBITAL;
    else if(currentMovment == MovmentType::MOV_ORBITAL)
        currentMovment = MovmentType::MOV_FRONT_BACK;
}

void Light::Movment(float increment)
{
    angle += lightSpeed*increment;
    if(currentMovment == MovmentType::MOV_FRONT_BACK) SetLightPosTop();
    else if(currentMovment == MovmentType::MOV_ORBITAL) SetLightPosOrbit();
}

void Light::SetLightPosTop()
{
    lightPos.x = cos(angle)*radius;
    lightPos.y = sin(angle)*radius;
    lightPos.z = cos(angle)*radius;
}

void Light::SetLightPosOrbit()
{
    lightPos.x = sin(angle)*radius;
    lightPos.y = 0.5f;
    lightPos.z = cos(angle)*radius;
}


