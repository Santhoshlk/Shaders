#pragma once
class ShaderProgram;

class Material
{
    float m_SpecularIntensity;
    float m_Shiny;

public:
    Material();
    Material(float SpecularIntensity = 4.f, float Shininess = 0.f);

    void UseMaterial(ShaderProgram& Shader);


    ~Material();

};

