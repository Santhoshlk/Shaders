#include "LightBase.h"
#include "ShaderProgram.h"

LightBase::LightBase(const glm::vec4& LightColor, float ambientIntensity) : ambientStrength(ambientIntensity)
{
    this->LightColor = LightColor;
  
}

LightBase::LightBase(const glm::vec3& LightDirection, float diffuseIntensity, const glm::vec4& LightColor, float ambientIntensity)
{
    this->LightDirection = LightDirection;
    this->LightColor = LightColor;
    diffuseStrength = diffuseIntensity;
    ambientStrength = ambientIntensity;
}

void LightBase::UseLight( ShaderProgram& LightShader)
{
    LightShader.Bind();

    LightShader.SetUniform4f("directionalLight.color",LightColor.x,LightColor.y,LightColor.z,LightColor.w);
    LightShader.SetUnifom1f("directionalLight.ambientStrength", ambientStrength);
    LightShader.SetUniform3f("directionalLight.Direction",LightDirection.x,LightDirection.y,LightDirection.z);
    LightShader.SetUnifom1f("directionalLight.diffuseStrength", diffuseStrength);
}

LightBase::~LightBase()
{
}
