#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#ifndef STB_IMAGE_IMPLEMENTATION
#include <STB_IMAGE/stb_image.h>
#endif


#include "ShaderProgram.h"

class BasicCube
{
private:
	unsigned int VAO;
	unsigned int VBO;
	unsigned int textures[6];

	void LoadTextures(std::string* paths);
public:
	BasicCube(std::string* paths);
	~BasicCube();

	void Draw(float* lightPos, ShaderProgram shader, glm::mat4 projection, glm::mat4 view, glm::mat4 model, unsigned int num);
};

