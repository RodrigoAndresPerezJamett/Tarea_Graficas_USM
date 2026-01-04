#shader fragment
#version 330 core

in vec3 FragPos;

out vec4 FragColor;

void main()
{      
	FragColor = vec4(1.0f/FragPos.x,1.0f/FragPos.z,1.0f/FragPos.z,1);
};