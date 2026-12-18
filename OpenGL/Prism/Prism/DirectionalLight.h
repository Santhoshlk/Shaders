#pragma once
#include "LightBase.h"
class DirectionalLight final :
    public LightBase
{
private:
    glm::vec3 LightDirection = glm::vec3(1.f,0.f,0.f);
public:

    DirectionalLight();

    DirectionalLight(const glm::vec3& LightDirection, const glm::vec4& light_color, float ambientIntensity, float diffuseIntensity);

    void UseLight(ShaderProgram& LightShader,int i = -1) override;

    glm::vec3 GetLightDirection() const;


    ~DirectionalLight() override;



};

