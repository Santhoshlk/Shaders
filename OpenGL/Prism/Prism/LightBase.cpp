#include "LightBase.h"
#include "ShaderProgram.h"

LightBase::LightBase()
{
}

LightBase::LightBase(const glm::vec4& LightColor, float ambientIntensity) : ambientStrength(ambientIntensity)
{
    this->LightColor = LightColor;
  
}

LightBase::LightBase( float diffuseIntensity, const glm::vec4& LightColor, float ambientIntensity)
{
    this->LightColor = LightColor;
    diffuseStrength = diffuseIntensity;
    ambientStrength = ambientIntensity;
}

void LightBase::UseLight( ShaderProgram& LightShader)
{
}

LightBase::~LightBase()
{
}
