#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "IDsHandler.h"
#include "commons.h"
#include "ShaderProgram.h"
#include <iostream>

class Quadrilateral
{	

private:
	unsigned int VBO, VAO, EBO;
public:
	unsigned int firstVertexId;
	float vertexes[44];
	Quadrilateral();
	Quadrilateral(Vertex vertices[], Color color);
	~Quadrilateral();
	void Draw(ShaderProgram shader, glm::mat4 projection, glm::mat4 view, glm::mat4 model, int drawIDColor);

	void UpdateVertexPosition(unsigned int vertexID, Vertex offset);
};

