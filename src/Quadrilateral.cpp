#include "hdrs\Quadrilateral.h"

Quadrilateral::Quadrilateral()
{
}

Quadrilateral::Quadrilateral(Vertex vertices[], Color color)
{
	float Vertices[44];

#pragma region Populate Vertices
	int id = 0;
	for (int i = 0; i < 4; i++)
	{
		//Setting Vertex positions 
		Vertices[11*i]    = vertices[i].x;
		Vertices[11*i +1] = vertices[i].y;
		Vertices[11*i +2] = vertices[i].z;

		//Setting Vertex ID color
		id = IDsHandler::GetInstance()->GetId();
		Color id_color = IDsHandler::GetInstance()->IdToRGB(id);
		Vertices[11 * i + 3] = id_color.r / 255.0f;
		Vertices[11 * i + 4] = id_color.g / 255.0f;
		Vertices[11 * i + 5] = id_color.b / 255.0f;

		//Setting Vertex color
		Vertices[11 * i + 6] = color.r;
		Vertices[11 * i + 7] = color.g;
		Vertices[11 * i + 8] = color.b;
	}

	firstVertexId = id - 3;

	Vertices[9] = 0.0f;
	Vertices[10] = 0.0f;
	Vertices[20] = 1.0f;
	Vertices[21] = 0.0f;
	Vertices[31] = 1.0f;
	Vertices[32] = 1.0f;
	Vertices[42] = 0.0f;
	Vertices[43] = 1.0f;
#pragma endregion

	for (int i = 0; i < 44; i++)
		vertexes[i] = Vertices[i];

	unsigned int indices[] = {  
		0, 1, 3,  
		1, 2, 3
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexes), vertexes, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(0 * sizeof(float)));
	glEnableVertexAttribArray(0);

	// id color attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// color attribute
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// texture coord attribute
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);
}

Quadrilateral::~Quadrilateral()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

void Quadrilateral::Draw(ShaderProgram shader, glm::mat4 projection, glm::mat4 view, glm::mat4 model, int drawIDColor)
{
	shader.Use();

	shader.SetUniform("showIDColor", drawIDColor);
	shader.TransformCoords(projection, "projection");
	shader.TransformCoords(view, "view");
	shader.TransformCoords(model, "model");

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}

void Quadrilateral::UpdateVertexPosition(unsigned int vertexID, Vertex offset)
{
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	float* ptr = (float*)glMapBuffer(GL_ARRAY_BUFFER, GL_READ_WRITE);
	if (ptr)
	{
		unsigned int vertexNum = vertexID - firstVertexId;

		vertexes[11 * vertexNum] += offset.x;
		vertexes[11 * vertexNum + 1] += offset.y;
		vertexes[11 * vertexNum + 2] += offset.z;

		glBufferData(GL_ARRAY_BUFFER, sizeof(vertexes), vertexes, GL_STATIC_DRAW);
		glUnmapBuffer(GL_ARRAY_BUFFER);
	}

	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
