#include <iostream>
#include <sstream>
#include <fstream>
#include "ShaderProgram.h"

#include "DirectionalLight.h"
#include "PointLight.h"

static const unsigned int MAX_POINT_LIGHTS = 5;

#pragma region ShaderClass
unsigned int ShaderProgram::CompileShader(unsigned int ShaderType, const std::string& Shader)
{

    unsigned int ShaderId = glCreateShader(ShaderType);

    const char* source = Shader.c_str();
    // u send the shader code into the shader
    int sourcelength = (int)strlen(source);
    glShaderSource(ShaderId, 1, &source, &sourcelength);

    // now u actully compile shader
    glCompileShader(ShaderId);

    int status;
    // shader error handling
    glGetShaderiv(ShaderId, GL_COMPILE_STATUS, &status);

    if (!status)
    {
        // now that means an error happened

        int InfoLength;
        glGetShaderiv(ShaderId, GL_INFO_LOG_LENGTH, &InfoLength);

        // need to display message
        // have stack allocation
        char* message = (char*)(alloca(InfoLength));

        glGetShaderInfoLog(ShaderId, InfoLength, &InfoLength, message);

        // now just print

        if (ShaderType == GL_VERTEX_SHADER)
        {
            std::cout << "U Have and error in ur vertex shader" << std::endl;
            std::cout << message << std::endl;
        }
        else
        {
            std::cout << "U Have and error in ur fragment shader" << std::endl;
            std::cout << message << std::endl;
        }
        return 0;
    }


    return ShaderId;
}

unsigned int ShaderProgram::CreateShaderProgram(const std::string& VertexShader, const std::string& FragmentShader)
{
    // create the program
    unsigned int ProgramId = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, VertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, FragmentShader);

    if (!vs || !fs)
    {
        return 0;
    }

    // u need to attach Shaders to Program
    glAttachShader(ProgramId, vs);
    glAttachShader(ProgramId, fs);

    glLinkProgram(ProgramId);
    glValidateProgram(ProgramId);


    int result;
    glGetProgramiv(ProgramId, GL_LINK_STATUS, &result);

    if (!result)
    {
        int length;
        glGetProgramiv(ProgramId, GL_INFO_LOG_LENGTH, &length);
        char* message = (char*)alloca(length);

        glGetProgramInfoLog(ProgramId, length, &length, message);
        std::cout << "There is an error in Program linking stage" << std::endl;
        std::cout << message << std::endl;
        glDeleteShader(vs);
        glDeleteShader(fs);
        return 0;
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return ProgramId;
}
ShaderProgram::ShaderProgram(const std::string& filetoParse)
{
    Shaders source = ParseFile(filetoParse);
    m_ProgramId = CreateShaderProgram(source.vs, source.fs);

    Bind();
}
#pragma endregion
    
#pragma region Uniforms
void ShaderProgram::SetUniform4f(const std::string& uniform, float f1, float f2, float f3, float f4)
{
    auto location = Uniformlocation(uniform);
    if (location == -1)
    {
        std::cout << "The Location is not valid" << std::endl;
        return;
    }
    glUniform4f(location, f1, f2, f3, f4);
}

void ShaderProgram::SetUniform1f(const std::string& uniform, float f1)
{
    auto location = Uniformlocation(uniform);
    if (location == -1)
    {
        std::cout << "The Location is not valid" << std::endl;
        return;
    }
    glUniform1f(location, f1);
}

void ShaderProgram::SetUniform1i(const std::string& uniform, int i)
{
    auto location = Uniformlocation(uniform);
    if (location == -1)
    {
        std::cout << "The Location is not valid" << std::endl;
        return;
    }
    glUniform1i(location, i);
}

void ShaderProgram::SetUniformMat4(const std::string& uniform, const glm::mat4& mat)
{
    auto location = Uniformlocation(uniform);
    if (location == -1)
    {
        std::cout << "The Location is not valid" << std::endl;
        return;
    }
    glUniformMatrix4fv(location, 1, GL_FALSE, &mat[0][0]);
}

void ShaderProgram::SetUniform3f(const std::string& uniform, float f1, float f2, float f3)
{
    auto location = Uniformlocation(uniform);

    if (location == -1)
    {
        std::cout << "The Location is not valid" << std::endl;
        return;
    }
    glUniform3f(location,f1,f2,f3);

}

int ShaderProgram::Uniformlocation(const std::string& uniform)
{
    if (!uniformcache.contains(uniform))
    {
       int location =  glGetUniformLocation(m_ProgramId, uniform.c_str());
       uniformcache.insert({uniform,location});
       return location;
    }
    return uniformcache[uniform];
}
#pragma endregion

#pragma region ShaderUse

void ShaderProgram::Bind() const
{
    glUseProgram(m_ProgramId);
}

void ShaderProgram::UnBind() const
{
    glUseProgram(0);
}

const unsigned int& ShaderProgram::getProgramId() const
{
    return m_ProgramId;
}

ShaderProgram::~ShaderProgram()
{
    glDeleteProgram(m_ProgramId);
}



Shaders ParseFile(const std::string& infile)
{

    //create an object of ifstream
    std::ifstream inf(infile);

    if (!inf)
    {
        std::cout << "I am not able to open the file" << std::endl;
        return { "","" };
    }

    // next create a array of sstream
    std::stringstream s[2];

    ShaderType st = ShaderType::none;
    std::string line;

    while (std::getline(inf, line))
    {
        // get the line check for #shader
        if (line.find("#shader") != std::string::npos)
        {
            // check if it is vertes
            if (line.find("vertex") != std::string::npos)
                st = ShaderType::vertex;
            if (line.find("fragment") != std::string::npos)
                st = ShaderType::fragment;
        }
        else
        {
            if (st == ShaderType::vertex)
            {
                s[0] << line << "\n";
            }
            else if (st == ShaderType::fragment)
            {
                s[1] << line << "\n";
            }
        }

    }

    // now just return the struct
    return { s[0].str(),s[1].str() };
}
#pragma endregion

#pragma region Multiple Lights
void ShaderProgram::UseDirectionalLights(DirectionalLight directionalLight[], unsigned int n)
{
    for (unsigned int i = 0; i < n; i++)
    {
        directionalLight[i].UseLight(*this, static_cast<int>(i));
    }
    SetUniform1i("directionalLightCount", static_cast<int>(n));

}

void ShaderProgram::
UsePointLights(PointLight pointlight[], unsigned int n)
{
    if (n > MAX_POINT_LIGHTS) n = MAX_POINT_LIGHTS;
    for (unsigned int i =0;i<n;i++)
    {
        pointlight[i].UseLight(*this,static_cast<int>(i));
    }
    SetUniform1i("pointLightCount",static_cast<int>(n));
}
#pragma endregion
