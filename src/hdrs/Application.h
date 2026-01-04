#pragma once
#include "commons.h"
#include "Application.h"
#include "IDsHandler.h"
#include "Quadrilateral.h"
#include "Camera.h"
#include "ShaderProgram.h"
#include "cubeMap.h"
#include "BasicCube.h"
#include "SimplexNoise.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

class Application
{
};

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window, Camera camera, float deltaTime);
unsigned int GetColorUnderMouse(GLFWwindow *window);

const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

bool flag = false;
bool flag2 = false;
bool displayTexture = false;

std::map<unsigned int, Quadrilateral*> quads;

void AddQuadReference(Quadrilateral* quad)
{
	unsigned int id = quad->firstVertexId;
	quads.insert(std::pair<unsigned int, Quadrilateral*>(id/4, quad));
};

unsigned int RollDice()
{
	return (rand() % 6) + 1;
}

float* Generate(float perlinNoise[][SIDE_LENGTH])
{
	unsigned int cont = 0;
	unsigned int multiplier = 1.5f;
	float vertexes[(SIDE_LENGTH - 1)*(SIDE_LENGTH - 1) * 6 * 3];

	for (unsigned int i = 0; i < SIDE_LENGTH - 1; i++)
	{
		for (unsigned int j = 0; j < SIDE_LENGTH - 1; j++)
		{
			vertexes[cont++] = multiplier * (i + 1);
			vertexes[cont++] = multiplier * j;
			vertexes[cont++] = perlinNoise[i + 1][j];

			vertexes[cont++] = multiplier * i;
			vertexes[cont++] = multiplier * j;
			vertexes[cont++] = perlinNoise[i][j];

			vertexes[cont++] = multiplier * i;
			vertexes[cont++] = multiplier * (j + 1);
			vertexes[cont++] = perlinNoise[i][j + 1];

			vertexes[cont++] = multiplier * (i + 1);
			vertexes[cont++] = multiplier * j;
			vertexes[cont++] = perlinNoise[i + 1][j];

			vertexes[cont++] = multiplier * (i + 1);
			vertexes[cont++] = multiplier * (j + 1);
			vertexes[cont++] = perlinNoise[i + 1][j + 1];

			vertexes[cont++] = multiplier * i;
			vertexes[cont++] = multiplier * (j + 1);
			vertexes[cont++] = perlinNoise[i][j + 1];
		}
	}

	return vertexes;
}