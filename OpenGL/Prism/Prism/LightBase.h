#pragma once
#include <glm/glm.hpp>

class ShaderProgram;

class LightBase
{
    glm::vec4 LightColor = glm::vec4(1.f);
    float ambientStrength = 1.f;
    float diffuseStrength = 1.f;

    glm::vec3 LightDirection = glm::vec3(1.f); 


public:


    LightBase(const glm::vec4& LightColor,float ambientIntensity);


    LightBase(const glm::vec3& LightDirection,float diffuseIntensity,const glm::vec4& LightColor, float ambientIntensity);
    // for a shader u pass them
    void UseLight( ShaderProgram& LightShader);


    ~LightBase();

};

