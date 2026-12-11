	#shader vertex

#version 460 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 normal;

uniform mat4 u_proj,u_view,u_model;

out vec2 v_uv;
out vec3 v_normal;

void main()
{
  gl_Position = u_proj * u_view * u_model * vec4(pos,1.f);
  v_uv = uv;

  v_normal = mat3(transpose(inverse(u_model))) * normal;
}


#shader fragment

#version 460 core

in vec2 v_uv;
in vec3 v_normal;
uniform sampler2D u_slot;

struct DirectionalLight
{
   vec4 color;
   float ambientStrength;
   vec3 Direction;
   float diffuseStrength;
};

uniform DirectionalLight directionalLight;

out vec4 Color;

void main()
{
   vec4 ambientColor = directionalLight.color * directionalLight.ambientStrength;

   float diffusefactor = max(dot(normalize(v_normal),normalize(directionalLight.Direction)),0.f);

   vec4 diffuseColor = directionalLight.color * directionalLight.diffuseStrength * diffusefactor;

   Color = texture(u_slot,v_uv*2.f) * (ambientColor + diffuseColor);
}