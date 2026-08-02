#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "stp.cpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

int main()
{
	//initiallizing glfw, specifying the openGl version (3.3) and loading the core profile verison of openGl
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//creating a window using glfw with its L and W along with a window name
	GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
	if (window == NULL) 
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);//Make this new window the primary focus for all upcoming OpenGL commands.

	//glfw gets the opengl graphics functions, typecasts for glad to load this functions
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	//Viewport
	glViewport(0, 0, 800, 600);//specifying OpenGl about the size of the window

	//callback function for reacting to changes
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	Shader ourShader("Shaders/default.vs", "Shaders/default.fs");

	//vertex data
	float vertices[] = 
	{
		 -0.5f,  0.5f, 0.0f,//top left
		 -0.5f, -0.5f, 0.0f,//bottom left
		  0.5f,  0.5f, 0.0f,//top right
		  0.5f, -0.5f, 0.0f //bottom right
	};

	unsigned int indices[] =
	{
		0, 1, 2, //first triangle
		1, 2, 3  //second triangle
	};

	//setting up VAO, VBO, EBO, texture
	unsigned int VBO, VAO, EBO, texture;
	//Generating object of each
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glGenTextures(1, &texture);

	glBindVertexArray(VAO);//bind Vertex Array object

	//copy out vertices array in a vertex buffer for OpenGl to use
	glBindBuffer(GL_ARRAY_BUFFER, VBO);//binding VBO to a target GL_ARRAY_BUFFER
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);//sending the veritces to VBO

	//copy our index array in a element buffer for OpenGl to use
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glBindTexture(GL_TEXTURE_2D, texture);//binding the texture object to GL_TEXTURE_2D
	// set the texture wrapping/filtering options (on the currently bound texture object)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// loading the texture to the RAM from hard drive
	int width, height, nrChannels;
	unsigned char* data = stbi_load("container.jpg", &width, &height, &nrChannels, 0);
	if (data)
	{
		//Transferring the image data from RAM to the GPU
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);

	//pointing to the address of the vertex data for OpenGl
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glClearColor(0.2f, 0.3f, 0.4f, 1.0f);

	//render loop/Game loop
	while (!glfwWindowShouldClose(window)) 
	{
		processInput(window);

		glClear(GL_COLOR_BUFFER_BIT);

		ourShader.use();
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glfwTerminate();
	return 0;
}

//changing the size of viewport as needed
void framebuffer_size_callback(GLFWwindow* window, int width, int height) 
{
	glViewport(0, 0, width, height);
}

//esc to close window
void processInput(GLFWwindow* window) 
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}
