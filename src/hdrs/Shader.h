#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

class Shader
{
private:
	unsigned int id;
	void CheckCompilation(GLenum type);

public:
	Shader(const char *filePath);
	~Shader();

	unsigned int GetId() { return this->id; }
};