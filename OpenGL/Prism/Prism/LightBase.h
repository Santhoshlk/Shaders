#pragma once
#include <glm/glm.hpp>

class ShaderProgram;

class LightBase
{
protected:
    glm::vec4 LightColor = glm::vec4(1.f);
    float ambientStrength = 1.f;
    float diffuseStrength = 1.f;

  


public:


    LightBase();
    LightBase(const glm::vec4& LightColor,float ambientIntensity);


    LightBase(float diffuseIntensity,const glm::vec4& LightColor, float ambientIntensity);
    // for a shader u pass them
  virtual  void UseLight( ShaderProgram& LightShader,int i = -1) = 0;


  glm::vec4 GetLightColor() const;
  float GetambientStrength() const;
  float GetdiffuseStrength() const;

    virtual ~LightBase();

};

