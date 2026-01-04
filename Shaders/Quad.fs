#shader fragment
#version 330 core

in vec3 FragPos;
in vec2 TexCoords;
in vec3 Color;

out vec4 FragColor;

uniform sampler2D texture1;
uniform sampler2D texture2;

uniform int showTexture;
uniform int showIDColor;

void main()
{

	FragColor = vec4(1.0f);

	if(showTexture != 0)
	{
		if(showIDColor != 0)
			FragColor = vec4(Color, 1.0f);
		else
			FragColor = mix(texture(texture1, TexCoords), texture(texture2, TexCoords), 0.2);
	}
	else 
	{
		
		FragColor = vec4(Color, 1.0f);
	}
};