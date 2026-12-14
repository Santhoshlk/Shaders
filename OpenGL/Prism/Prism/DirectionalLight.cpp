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

void DirectionalLight::UseLight(ShaderProgram& LightShader)
{

    LightShader.Bind();

    LightShader.SetUniform4f("directionalLight.color", LightColor.x, LightColor.y, LightColor.z, LightColor.w);
    LightShader.SetUnifom1f("directionalLight.ambientStrength", ambientStrength);
    LightShader.SetUniform3f("directionalLight.Direction", LightDirection.x, LightDirection.y, LightDirection.z);
    LightShader.SetUnifom1f("directionalLight.diffuseStrength", diffuseStrength);
}

DirectionalLight::~DirectionalLight()
{

}
