#shader vertex
#version 460 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 normal;

uniform mat4 u_proj,u_view,u_model;

out vec3 v_normal;
out vec2 v_uv;


void main()
{
   gl_Position = u_proj* u_view * u_model *vec4(pos,1.f);
   v_uv = uv;
   v_normal = mat3(transpose(inverse(model))) * normal;
}


#shader fragment
#version 460 core

out vec4 Color;
uniform sampler2D texslot;

in vec3 v_normal;
in vec2 v_uv;

// create a struct

struct DirectionalLight
{
   vec4 LightColor;
   float AmbientIntensity;
   float DiffuseIntensity;
   vec3 LightDirection;
};
uniform DirectionalLight Directionallight;

void main()
{
   vec4 texColor = texture(texslot,v_uv*2.f);

   vec4 ambientColor = Directionallight.LightColor * Directionallight.AmbientIntensity;

   float DiffuseFactor = max(dot(normalize(v_normal),normalize(Directionallight.LightDirection),0);

   vec4 DiffuseColor = Directionallight.LightColor * Directionallight.DiffuseIntensity * DiffuseFactor;

   Color = texColor * (ambientColor+DiffuseColor);

}