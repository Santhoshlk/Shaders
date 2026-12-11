#shader vertex 
	#version 460 core


layout(location = 0) in vec2 Pos;
layout(location = 1) in vec2 texcoord;
layout(location = 2) in vec3 color;

uniform mat4 u_mvp;
out vec2 v_texcoord;
out vec3 v_color;

void main()
{
   gl_Position = u_mvp*vec4(vec3(Pos,0.f),1.f);
   v_texcoord = texcoord;
   v_color = color;
}

#shader fragment
#version 460 core


uniform sampler2D u_TexSlot;
uniform float u_alpha;
in vec2 v_texcoord;
in vec3 v_color;
layout(location = 0)out vec4 Color;


void main()
{

   vec4 texcolor = texture(u_TexSlot,v_texcoord);
   Color = texcolor;
   
}
