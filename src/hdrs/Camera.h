#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include "hdrs/IDsHandler.h"

class Camera
{
private:
	static bool   firstMouse;
	static double lastX;
	static double lastY;
	static float sensitivity;
	float speed;
	GLFWwindow* window;
	float rollDegreeAngle = 0.5f;
public:
	static enum Camera_Input {
		FORWARD,
		BACKWARD,
		LEFT,
		RIGHT,
		UP,
		DOWN,
		ROLL_LEFT,
		ROLL_RIGHT,
		MOUSE_VISIBILITY
	};
	static glm::vec3 position;
	static glm::vec3 front;
	static glm::vec3 up;
	static glm::vec3 right;
	
	static double xoffset;
	static double yoffset;

	static bool isMouseVisible;
	static float fov;

	Camera(GLFWwindow* window);
	~Camera();

	void ProcessKeyboard(Camera_Input input, float deltaTime);
	glm::mat4 GetViewMatrix();
	glm::mat4 GetProjectionMatrix(); //TODO: Manejar width y height al agrandar o achicar ventana

	static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

	void Roll(float angle);
	void HandlePick(float deltaTime, unsigned int VertexIDSelected, std::map<unsigned int, Quadrilateral*> quads);
	void HandleMouseVisibility();
};


