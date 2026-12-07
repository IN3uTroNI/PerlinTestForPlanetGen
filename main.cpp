//------- Ignore this ----------
#include<filesystem>
#include <vector>

#include "EBO.h"
#include "headers/Perlin.h"
#include "VAO.h"
#include "headers/shaderClass.h"
#include "headers/imgui/imgui.h"
#include "headers/imgui/backends/imgui_impl_glfw.h"
#include "headers/imgui/backends/imgui_impl_opengl3.h"
#include <glm/gtc/matrix_transform.hpp>

namespace fs = std::filesystem;
//------------------------------

#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<stb/stb_image.h>

#include"shaderClass.h"

#include"Colors.h"
float speed = 0.0f;

bool DrawPerlinMenu(PerlinConfig &config) {
	bool changed = false;

	ImGui::Begin("Perlin Settings");
	changed |= ImGui::SliderFloat("Scale", &config.scale, 1.1f, 100.0f);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderInt("Size", &config.size, 32, 512);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderInt("Octaves", &config.octave, 2, 8);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderFloat("Lacunarity", &config.lacunarity, 1.5f, 3.5f);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderFloat("Persistance", &config.persistence, 0.0f, 1.0f);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderInt("Seed", &config.seed, 0, 100);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	changed |= ImGui::SliderFloat("Speed", &speed, 0, 10);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;


	ImGui::Text("Vertices: %d", config.size * config.size);

	ImGui::End();
	return changed;
}


int main()
{
	glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
	// Initialize GLFW
	glfwInit();

	// Tell GLFW what version of OpenGL we are using
	// In this case we are using OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// Tell GLFW we are using the CORE profile
	// So that means we only have the modern functions
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);



	// Create a GLFWwindow object of 1000 by 1000 pixels, naming it "YoutubeOpenGL"
	GLFWwindow* window = glfwCreateWindow(800, 800, "ITWorks", NULL, NULL);
	// Error check if the window fails to create
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	// Introduce the window into the current context
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	gladLoadGL();
	// Specify the viewport of OpenGL in the Window
	// In this case the viewport goes from x = 0, y = 0, to x = 1000, y = 1000
	glViewport(0, 0, 800, 800);


	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");




	// Create the config, heightmap, and the vert and ind, to be used
	PerlinConfig config;
	std::vector<float> HeihgtMap;
	std::vector<GLfloat> verticies;
	std::vector<GLuint> indicies;

	// Create the map
	CreatePerlin(config, HeihgtMap );
	// Build the mesh form the heightmap to be given to the verticies and indices
	BuildMesh(config, HeihgtMap, verticies, indicies);

	// Create Triangle
	VAO VAO1;
	VAO1.Bind();
	VBO VBO1(verticies.data(), verticies.size() * sizeof(float));
	EBO EBO1(indicies.data(), indicies.size() * sizeof(GLuint));

	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 7 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 7 * sizeof(float), (void*)(3 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 2, 1, GL_FLOAT, 7 * sizeof(float), (void*)(6 * sizeof(float)));

	VAO1.Unbind();
	VBO1.Unbind();
	EBO1.Unbind();


	// Generates Shader object using shaders default.vert and default.frag
	shader shaderProgram("src/default.vert", "src/default.frag");


	bool dirty = true;



	glEnable(GL_DEPTH_TEST);
	while (!glfwWindowShouldClose(window))
	{
		// Specify the color of the background
		glClearColor(0.102f, 0.102f, 0.140f, 1.0f);


		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		if (DrawPerlinMenu(config)) dirty = true;
		VAO1.Bind();
		if (dirty) {
			CreatePerlin(config, HeihgtMap);
			BuildMesh(config, HeihgtMap, verticies, indicies);

			glBindBuffer(GL_ARRAY_BUFFER, VBO1.ID);
			glBufferData(GL_ARRAY_BUFFER, verticies.size() * sizeof(GLfloat),
						 verticies.data(), GL_DYNAMIC_DRAW);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1.ID);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(GLuint),
						 indicies.data(), GL_DYNAMIC_DRAW);
			dirty = false;
		}


		// Clean the back buffer and assign the new color to it
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// Tell OpenGL which Shader Program we want to use
		shaderProgram.Activate();

		GLint timeLoc = glGetUniformLocation(shaderProgram.ID, "time");
		glUniform1f(timeLoc, (float)glfwGetTime());

		glm::mat4 model = glm::rotate(glm::mat4(1.0f), (float)glfwGetTime() * speed, glm::vec3(0, 1, 0));
		glm::mat4 view  = glm::lookAt(glm::vec3(0, 0, 3.5f), glm::vec3(0), glm::vec3(0, 1, 0));
		glm::mat4 proj  = glm::perspective(glm::radians(45.0f), 1.0f, 0.1f, 100.0f);
		glm::mat4 mvp   = proj * view * model;

		glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "mvp"), 1, GL_FALSE, &mvp[0][0]);


		glDrawElements(GL_TRIANGLES, (GLsizei)indicies.size(), GL_UNSIGNED_INT, (void*)0);

		// draw ImGui on top
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// Swap the back buffer with the front buffer
		glfwSwapBuffers(window);
		// Take care of all GLFW events
		glfwPollEvents();

	}


	// Main while loop

	VAO1.Delete();
	VBO1.Delete();
	EBO1.Delete();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();


	shaderProgram.Delete();
	// Delete window before ending the program
	glfwDestroyWindow(window);
	// Terminate GLFW before ending the program
	glfwTerminate();
	return 0;
}


