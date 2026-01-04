#shader vertex
#version 330 core
layout(location = 0) in vec3 aPos;   
layout(location = 1) in vec3 aIdColor; 
layout(location = 2) in vec3 aColor; 
layout(location = 3) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform int showIDColor;

out vec3 FragPos;
out vec2 TexCoords;
out vec3 Color;

void main()
{
	gl_Position = projection * view * model * vec4(aPos, 1.0);
	FragPos = vec3(model * vec4(aPos, 1.0));
	TexCoords = aTexCoord;
	if(showIDColor != 0)
	{
		Color = aIdColor;
	}
	else
	{
		Color = aColor;
	}
};