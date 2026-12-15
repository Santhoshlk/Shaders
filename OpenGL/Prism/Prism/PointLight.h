#pragma once
#include "LightBase.h"

class PointLight :
    public LightBase
{
    glm::vec3 Position;
    float a, b, c;
public:
    PointLight();

    PointLight(const glm::vec3& light_position,const glm::vec4& light_color,float ambientIntensity,float diffuseIntensity, float a, float b, float c);

    void UseLight(ShaderProgram& LightShader,int i = -1) override;

    ~PointLight() override;

    glm::vec3 GetPosition() const;
    float Geta() const;
    float Getb() const;
    float Getc() const;

};

