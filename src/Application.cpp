#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "STB_IMAGE/stb_image.h"

#include "hdrs/Application.h"

int main()
{
	srand((int)time(0));

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Tarea Graficas", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glEnable(GL_DEPTH_TEST);

	stbi_set_flip_vertically_on_load(true);

	Camera camera = Camera(window);

	ShaderProgram* quadShader = new ShaderProgram("Shaders/Quad.vs", "Shaders/Quad.fs");
	quadShader->Use();
	quadShader->SetUniform("showIDColor", 0);

#pragma region RED QUAD

	Vertex v1 = { -0.5f, 0.5f, -0.5f };
	Vertex v2 = {  0.5f, 0.5f, -0.5f };
	Vertex v3 = {  0.5f, 0.5f,  0.5f };
	Vertex v4 = { -0.5f, 0.5f,  0.5f };
	
	Color color = { 1.0f, 0.0f, 0.0f };

	Vertex quad_vertexes[] = {
		v1, v2, v3, v4
	};

	Quadrilateral* redQuad = new Quadrilateral(quad_vertexes, color);
	AddQuadReference(redQuad);

#pragma endregion RED QUAD

#pragma region GREEN QUAD
	v1 = { -0.5f, -0.5f, 0.5f };
	v2 = {  0.5f, -0.5f, 0.5f };
	v3 = {  0.5f,  0.5f, 0.5f };
	v4 = { -0.5f,  0.5f, 0.5f };

	color = { 0.0f, 1.0f, 0.0f };
	Vertex quad_vertexes2[] = {
		v1, v2, v3, v4
	};

	Quadrilateral* greenQuad = new Quadrilateral(quad_vertexes2, color);
	AddQuadReference(greenQuad);
#pragma endregion GREEN QUAD

#pragma region BLUE QUAD
	v1 = { -0.5f,  0.5f,  0.5f };
	v2 = { -0.5f,  0.5f, -0.5f };
	v3 = { -0.5f, -0.5f, -0.5f };
	v4 = { -0.5f, -0.5f,  0.5f };

	color = { 0.0f, 0.0f, 1.0f };
	Vertex quad_vertexes3[] = {
		v1, v2, v3, v4
	};

	Quadrilateral* blueQuad = new Quadrilateral(quad_vertexes3, color);
	AddQuadReference(blueQuad);
#pragma endregion BLUE QUAD

#pragma region cubeMap

	ShaderProgram cubeMapSP = ShaderProgram("Shaders/cubeMap.vs", "Shaders/cubeMap.fs");
	cubeMapSP.SetUniform("skybox", 0);
	std::vector<std::string> faces
	{
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/right.jpg",
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/left.jpg",
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/top.jpg",
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/bottom.jpg",
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/front.jpg",
		"C:/dev/TareaGraficas/TareaGraficas/resources/textures/skybox/back.jpg"
	};
	cubeMap cMap = cubeMap(faces);
#pragma endregion

#pragma region DICE
	float lightPos[] = {1.0f, 1.0f, 1.0f};
	double diceRolledTime;
	unsigned int diceNumber = RollDice();
	std::string diceTextures[] = 
	{
		"resources/textures/DiceNumbers/1.jpg",
		"resources/textures/DiceNumbers/2.jpg",
		"resources/textures/DiceNumbers/3.jpg",
		"resources/textures/DiceNumbers/4.jpg",
		"resources/textures/DiceNumbers/5.jpg",
		"resources/textures/DiceNumbers/6.jpg"
	};
	BasicCube dice = BasicCube(diceTextures);

	ShaderProgram diceShader = ShaderProgram("Shaders/vertex.vs", "Shaders/fragment.fs");
#pragma endregion

#pragma region PERLIN NOISE PLANE
	SimplexNoise PNGenerator = SimplexNoise();
	float zCoords[SIDE_LENGTH][SIDE_LENGTH];

	for (int x = 0; x < SIDE_LENGTH; x++) {
		for (int y = 0; y < SIDE_LENGTH; y++)
		{
			zCoords[x][y] = PNGenerator.noise(x, y);
		}
	}

	float* arr = Generate(zCoords);
	float vertexes[(SIDE_LENGTH - 1)*(SIDE_LENGTH - 1) * 6 * 3];
	for (int i = 0; i < (SIDE_LENGTH - 1)*(SIDE_LENGTH - 1) * 6 * 3; i++) {
		vertexes[i] = arr[i];
	}

	ShaderProgram perlinShader = ShaderProgram("Shaders/perlin.vs", "Shaders/perlin.fs");
	perlinShader.Use();
	unsigned int VAO;
	unsigned int VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexes), vertexes, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)(0 * sizeof(float)));
	glEnableVertexAttribArray(0);
#pragma endregion

	unsigned int texture1, texture2;
	
#pragma region texture 1
	glGenTextures(1, &texture1);
	glBindTexture(GL_TEXTURE_2D, texture1);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width, height, nrChannels;

	unsigned char *data = stbi_load("resources/textures/textura_lava.jpg", &width, &height, &nrChannels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);
#pragma endregion
	
#pragma region texture 2
	glGenTextures(1, &texture2);
	glBindTexture(GL_TEXTURE_2D, texture2);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	data = stbi_load("resources/textures/textura.png", &width, &height, &nrChannels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);
#pragma endregion

	quadShader->SetUniform("texture1", 0);
	quadShader->SetUniform("texture2", 1);
	glm::mat4 projection;
	glm::mat4 view;
	glm::mat4 model = glm::mat4(1.0f);

	double time;
	float deltaTime = 0.0f;
	float lastFrame = 0.0f;
	unsigned int vertexIDSelected = -1;
	bool vertexSelected = false;

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture1);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, texture2);

	float x = 0.0f;
	diceRolledTime = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
#pragma region update/refresh basics of new Frame
		glClearColor(0.4f, 0.3f, 0.6f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		time = glfwGetTime();
		deltaTime = time - lastFrame;
		lastFrame = time;
		
		processInput(window, camera, deltaTime);
#pragma region DISPLAY/HIDDE TEXTURE WITH T
		if (flag2 && glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE)
		{
			flag2 = false;

			displayTexture = !displayTexture;
			quadShader->Use();
			quadShader->SetUniform("showTexture", (int)displayTexture);
		}
		if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
			flag2 = true;
#pragma endregion

		projection = camera.GetProjectionMatrix();
		view = camera.GetViewMatrix();

#pragma endregion

#pragma region PICK AND MOVE VERTEX OF QUAD
		if (camera.isMouseVisible && !vertexSelected)
		{
			redQuad->Draw(*quadShader, projection, view, model, 1);
			greenQuad->Draw(*quadShader, projection, view, model, 1);
			blueQuad->Draw(*quadShader, projection, view, model, 1);

			vertexIDSelected = GetColorUnderMouse(window);
		}

		if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		{
			camera.HandlePick(deltaTime, vertexIDSelected, quads);
			vertexSelected = true;
		}
		else
			vertexSelected = false;


		glClearColor(0.4f, 0.3f, 0.6f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
#pragma endregion
		
#pragma region Quadrilaterals
		//redQuad->Draw(*quadShader, projection, view, model, 0);
		//greenQuad->Draw(*quadShader, projection, view, model, 0);
		//blueQuad->Draw(*quadShader, projection, view, model, 0);
#pragma endregion
		
#pragma region Dice Roll
		//if (time - diceRolledTime > 5) {
		//	diceNumber = RollDice();
		//	diceRolledTime = time;
		//	model = glm::mat4(1.0f);
		//	x = 0.0f;
		//}
		//if (time - diceRolledTime < 2.8)
		//{
		//	float curve = (1.4f * x) - 0.2f*(x*x);
		//	model = glm::mat4(1.0f);
		//	model = glm::translate(model, 1.6f*glm::vec3(0.0f, curve, -x));
		//	model = glm::rotate(model, 3.5f*x, glm::vec3(0.2f, .5f, .8f));
		//}
		//
		//dice.Draw(lightPos, diceShader, projection, view, model, diceNumber);
#pragma endregion
		
#pragma region Perlin Draw
		perlinShader.Use();
		perlinShader.TransformCoords(projection, "projection");
		perlinShader.TransformCoords(view, "view");
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0, 0.0, 0.0));
		model = glm::translate(model, glm::vec3(0.0f));
		perlinShader.TransformCoords(model, "model");
		
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 6* SIDE_LENGTH *SIDE_LENGTH);
#pragma endregion


		x += 2*deltaTime;
		glfwSwapBuffers(window);
		glfwPollEvents();
	}


	redQuad->~Quadrilateral();
	greenQuad->~Quadrilateral();
	blueQuad->~Quadrilateral();

	glfwTerminate();
	return 0;
}

void processInput(GLFWwindow *window, Camera camera, float deltaTime)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::FORWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::BACKWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::RIGHT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::UP, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::DOWN, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::ROLL_LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		camera.ProcessKeyboard(Camera::ROLL_RIGHT, deltaTime);
#pragma region DISPLAY/HIDDE MOUSE WITH V
	if (flag && glfwGetKey(window, GLFW_KEY_V) == GLFW_RELEASE)
	{
		flag = false;
		camera.ProcessKeyboard(Camera::MOUSE_VISIBILITY, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
		flag = true;
#pragma endregion
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

unsigned int GetColorUnderMouse(GLFWwindow* window)
{
	glFlush();
	glFinish();

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	unsigned char data[4];

	double xPos, yPos;
	glfwGetCursorPos(window, &xPos, &yPos);
	glReadPixels(xPos, SCR_HEIGHT - yPos, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);

	return data[0] + data[1] * 256 + data[2] * 256 * 256; //ID VERTICE SELECCIONADO
}