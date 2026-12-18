#include "DirectionalLight.h"

#include "ShaderProgram.h"

DirectionalLight::DirectionalLight()
{
    // u have light Color Direction Ambient Intensity Diffuse Intensity

    ambientStrength = 1.f;
    diffuseStrength = 1.f;
    LightColor = glm::vec4(1.f, 1.f, 1.f, 1.f);
}

DirectionalLight::DirectionalLight(const glm::vec3& LightDirection, const glm::vec4& light_color, float ambientIntensity,
    float diffuseIntensity)
{
    this->LightDirection = LightDirection;
    this->LightColor = light_color;
    ambientStrength = ambientIntensity;
    diffuseStrength = diffuseIntensity;
}

void DirectionalLight::UseLight(ShaderProgram& LightShader,int i)
{

    LightShader.Bind();

    if (i == -1)
    {
        LightShader.SetUniform4f("directionalLight.Base.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
        LightShader.SetUniform1f("directionalLight.Base.ambientStrength", ambientStrength);
        LightShader.SetUniform3f("directionalLight.Direction", LightDirection.x, LightDirection.y, LightDirection.z);
        LightShader.SetUniform1f("directionalLight.Base.diffuseStrength", diffuseStrength);
    }
    else
    {
        LightShader.SetUniform4f("directionalLight["+std::to_string(i)+"].Base.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
        LightShader.SetUniform1f("directionalLight[" + std::to_string(i) + "].Base.ambientStrength", ambientStrength);
        LightShader.SetUniform3f("directionalLight[" + std::to_string(i) + "].Direction", LightDirection.x, LightDirection.y, LightDirection.z);
        LightShader.SetUniform1f("directionalLight[" + std::to_string(i) + "].Base.diffuseStrength", diffuseStrength);
    }

  
}

glm::vec3 DirectionalLight::GetLightDirection() const
{
    return LightDirection;
}

DirectionalLight::~DirectionalLight()
{

}
