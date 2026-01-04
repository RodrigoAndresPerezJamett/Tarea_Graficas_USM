#pragma once
#include <iostream>
#include <vector>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#ifndef STB_IMAGE_IMPLEMENTATION
	#include <STB_IMAGE/stb_image.h>
#endif

#include "ShaderProgram.h"

class cubeMap
{
private:
	unsigned int textureID;
	std::vector<std::string> facesPath;
	unsigned int VAO;
	unsigned int VBO;
public:
	cubeMap(std::vector<std::string> facesPath);
	void LoadCubeMap();
	void Draw(ShaderProgram shader, glm::mat4 projection, glm::mat4 view);
	unsigned int GetTextureID() { return textureID; }
	unsigned int GetVAO() { return VAO; }
};