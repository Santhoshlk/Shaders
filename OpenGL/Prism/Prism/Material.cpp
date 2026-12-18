#include "Material.h"
#include <iostream>
#include "ShaderProgram.h"

Material::Material()
{
    m_SpecularIntensity = 4.f;
    m_Shiny = 0.f;
}

Material::Material(float SpecularIntensity, float Shininess) : m_SpecularIntensity(SpecularIntensity), m_Shiny(Shininess)
{

}

Material::~Material()
{
    std::cout << "The Material has been Destroyed" << std::endl;
    m_SpecularIntensity = -1.f;
    m_Shiny = -1.f;
}

void Material::UseMaterial(ShaderProgram& Shader)
{
    Shader.Bind();

    Shader.SetUniform1f("material.SpecularIntensity",m_SpecularIntensity);
    Shader.SetUniform1f("material.Shiny",m_Shiny);

}
