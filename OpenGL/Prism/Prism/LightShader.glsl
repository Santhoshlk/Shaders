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

// Constant Values ~Begin
   const  int MAX_POINT_LIGHTS = 5;

// Constant Values ~End

in vec2 v_uv;
in vec3 v_normal;
in vec3 FragPosition;
uniform sampler2D u_slot;

struct Light
{
    vec4 color;
   float ambientStrength;
   float diffuseStrength;
};


struct DirectionalLight
{
   Light Base;
   vec3 Direction;   
};

struct PointLight
{
   Light Base;
   vec3 Position;
   float a,b,c;

};

struct Material
{
   float SpecularIntensity;
   float Shiny;
};
uniform int pointLightCount;

uniform DirectionalLight directionalLight;
uniform PointLight pointLight[MAX_POINT_LIGHTS];

uniform Material material;

uniform vec3 u_viewpos;

out vec4 Color;

vec4 ColorbyLight(Light base ,vec3 Direction)
{
   
   vec4 ambientColor = base.color * base.ambientStrength;

   float diffusefactor = max(dot(normalize(v_normal),normalize(-Direction)),0.f);

   vec4 diffuseColor = base.color * base.diffuseStrength * diffusefactor;


   vec4 SpecularColor = vec4(0.f);

   if(diffusefactor > 0.f)
   {
     // view directional vector
	 vec3 viewdir = normalize(u_viewpos - FragPosition);
     
	 vec3 Reflectdir = reflect(Direction,normalize(v_normal));

	 float SpecularFactor = max(dot(viewdir,Reflectdir),0.f);

	 if(SpecularFactor > 0.f)
	 {
	    SpecularFactor = pow(SpecularFactor,material.Shiny);

		SpecularColor = base.color * material.SpecularIntensity * SpecularFactor;
	 }
   }
  
   return ambientColor + diffuseColor + SpecularColor;
}

float attenuation(float quad,float linear,float constant,float distance)
{
   return 1.f/(quad*pow(distance,2.f)+linear*pow(distance,1.f)+constant);
}

vec4 PointLightsColor()
{
   vec4 finalPointLightColor = vec4(0.f);

   for(int i = 0;i < pointLightCount;i++)
   {
       //note : Please give inward Direction

	  vec3 lightDirection =  normalize(FragPosition - pointLight[i].Position);
      float dist = length(FragPosition - pointLight[i].Position);
      finalPointLightColor = finalPointLightColor + ColorbyLight(pointLight[i].Base,lightDirection)*attenuation(pointLight[i].a,pointLight[i].b,pointLight[i].c,dist);
   }
   return finalPointLightColor;
}

vec4 DirectionalLightColor()
{
  return ColorbyLight(directionalLight.Base,directionalLight.Direction);
}


void main()
{
   Color = texture(u_slot,2*v_uv) * (PointLightsColor()+DirectionalLightColor());
}