#include "PointLight.h"

#include "ShaderProgram.h"

PointLight::PointLight()
{
    // color  Position  ambient strength diffuse strength
    LightColor = glm::vec4(1.f);
    Position = glm::vec3(0.f);
    ambientStrength = 1.f;
    diffuseStrength = 1.f;
    a = 0.5f;
    b = 0.8f;
    c = 1.f;

}

PointLight::PointLight(const glm::vec3& light_position, const glm::vec4& light_color, float ambientIntensity,
    float diffuseIntensity,float a,float b,float c) : Position(light_position) , a (a) , b(b),c(c)
{
    LightColor = light_color;
    ambientStrength = ambientIntensity;
    diffuseStrength = diffuseIntensity;
}

void PointLight::UseLight(ShaderProgram& LightShader,int i)
{
    LightShader.Bind();
    
}

PointLight::~PointLight()
{

}

glm::vec3 PointLight::GetPosition() const
{
    return Position;
}



float PointLight::Geta() const
{
    return a;
}

float PointLight::Getb() const
{
    return b;
}

float PointLight::Getc() const
{
    return c;
}
