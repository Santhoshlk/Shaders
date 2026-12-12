	#shader vertex

#version 460 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec3 normal;

uniform mat4 u_proj,u_view,u_model;

out vec2 v_uv;
out vec3 v_normal;
out vec3 FragPosition;

void main()
{
  gl_Position = u_proj * u_view * u_model * vec4(pos,1.f);
  v_uv = uv;

  v_normal = mat3(transpose(inverse(u_model))) * normal;

  FragPosition = (u_model*vec4(pos,1.f)).xyz;
}


#shader fragment

#version 460 core

in vec2 v_uv;
in vec3 v_normal;
in vec3 FragPosition;
uniform sampler2D u_slot;

struct DirectionalLight
{
   vec4 color;
   float ambientStrength;
   vec3 Direction;
   float diffuseStrength;
};

struct Material
{
   float SpecularIntensity;
   float Shiny;
};

uniform DirectionalLight directionalLight;

uniform Material material;

uniform vec3 u_viewpos;

out vec4 Color;

void main()
{
   vec4 ambientColor = directionalLight.color * directionalLight.ambientStrength;

   float diffusefactor = max(dot(normalize(v_normal),normalize(directionalLight.Direction)),0.f);

   vec4 diffuseColor = directionalLight.color * directionalLight.diffuseStrength * diffusefactor;


   vec4 SpecularColor = vec4(0.f);

   if(diffusefactor > 0.f)
   {
     // view directional vector
	 vec3 viewdir = normalize(u_viewpos - FragPosition);
     
	 vec3 Reflectdir = reflect(directionalLight.Direction,normalize(v_normal));

	 float SpecularFactor = max(dot(viewdir,Reflectdir),0.f);

	 if(SpecularFactor > 0.f)
	 {
	    SpecularFactor = pow(SpecularFactor,material.Shiny);

		SpecularColor = directionalLight.color * material.SpecularIntensity * SpecularFactor;
	 }
   }
   Color = texture(u_slot,v_uv*2.f) * (ambientColor + diffuseColor+ SpecularColor);
}