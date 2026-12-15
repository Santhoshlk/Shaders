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

glm::vec4 LightBase::GetLightColor() const
{
    return LightColor;
}

float LightBase::GetambientStrength() const
{
    return ambientStrength;
}

float LightBase::GetdiffuseStrength() const
{
    return diffuseStrength;
}

LightBase::~LightBase()
{
}
