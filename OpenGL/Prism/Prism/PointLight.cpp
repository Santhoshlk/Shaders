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

    if (i == -1)
    {
        LightShader.SetUniform3f("pointLight.Position",Position.x,Position.y,Position.z);
        LightShader.SetUniform4f("pointLight.Base.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
        LightShader.SetUniform1f("pointLight.Base.ambientStrength", ambientStrength);
        LightShader.SetUniform1f("pointLight.Base.diffuseStrength", diffuseStrength);
        LightShader.SetUniform1f("pointLight.a", a);
        LightShader.SetUniform1f("pointLight.b", b);
        LightShader.SetUniform1f("pointLight.c", c);
    }
    else
    {

        LightShader.SetUniform3f("pointLight[" + std::to_string(i) + "].Position", Position.x, Position.y, Position.z);
        LightShader.SetUniform4f("pointLight[" + std::to_string(i) + "].Base.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
        LightShader.SetUniform1f("pointLight[" + std::to_string(i) + "].Base.ambientStrength", ambientStrength);
        LightShader.SetUniform1f("pointLight[" + std::to_string(i) + "].Base.diffuseStrength", diffuseStrength);
        LightShader.SetUniform1f("pointLight[" + std::to_string(i) + "].a", a);
        LightShader.SetUniform1f("pointLight[" + std::to_string(i) + "].b", b);
        LightShader.SetUniform1f("pointLight[" + std::to_string(i) + "].c", c);
    }
    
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
