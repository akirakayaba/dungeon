#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdlib.h>
#include <iostream>
#include <iomanip> // Add this for std::setprecision
#include <sstream> // Add this for std::ostringstream
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>

#include "ShaderManager/cShaderManager.h"
#include "VAOmanager/cVAOManager.h"
#include "keyCallBack.h"
#include "VAOmanager/meshObject.h"
#include "transforms.h"
#include "LightManager/cLightManager.h"
#include "LightManipulator.h"
#include "FlyCamera/cBasicFlyCamera.h"
#include "FlyCamera/mouse_keyboard_async.h"
#include "TextureManager/cBasicTextureManager.h"
#include "TextureManager/LoadTextures.h"
#include "TransperancyManager/TransperancyManager.h"
#include "DayNightCycle.h" // Add this include
#include "SkyboxManager.h"

glm::vec3 g_cameraEye = glm::vec3(20.0, -6260.0, 700.0f);
//glm::vec3 g_cameraEye = glm::vec3(2743.97, -4020.41, 481.652f);
glm::vec3 cameraTarget = glm::vec3(0.0f, 80.0f, -1600.0f);
glm::vec4 celestial_one = glm::vec4(0.0f, 80.0f, 2500.0f, 1.0f);
cVAOManager* meshManager;
cLightManager* lightManager;
cBasicFlyCamera* g_pFlyCamera;
cBasicTextureManager* g_pTextManager;
DayNightCycle* g_dayNightCycle; // Add day/night cycle global

/*trans forms and thier repeats*/
std::vector<meshObject> allMeshTransforms;
std::vector<meshObject> allIlluminates;
std::map < std::string, int> allMeshRepeats;
std::map<std::string, std::string> txt_map;
std::vector<meshObject> transp_objs;
std::vector<meshObject>o_transp_objs;
size_t g_selectedModelIndex;

int main(void) {
	GLFWwindow* window;
	GLuint program;

	if (!glfwInit())
	{
		std::cout << "Failed to initialize GLFW" << std::endl;
		exit(EXIT_FAILURE);
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(1200, 800, "akiras dungeon", NULL, NULL);
	if (!window) {
		glfwTerminate();
		std::cout << "Failed to open window" << std::endl;
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	// Use the unified callback that handles everything
	glfwSetKeyCallback(window, key_call_back);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetCursorEnterCallback(window, cursor_enter_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	//glfwSetScrollCallback(window, scroll_callback);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	glfwSwapInterval(1);

	/*initialising shaders*/
	cShaderManager* shaderManager = new cShaderManager();
	shaderManager->setBasePath("assets/shaders/");

	cShaderManager::cShader vertex_shader, fragment_shader;
	vertex_shader.fileName = "vertex_shader.glsl";
	fragment_shader.fileName = "fragment_shader.glsl";

	if (shaderManager->createProgramFromFile("shader", vertex_shader, fragment_shader))
		std::cout << "Shaders created successfully" << std::endl;
	else
		std::cout << "Shaders ceation failed" << std::endl;

	program = shaderManager->getIDFromFriendlyName("shader");

	g_pTextManager = new cBasicTextureManager();


	loadTransforms("assets/transforms.csv");
	loadTransformsIntoVAO(program, true, true);
	loadAllTextures();
	loadLights(program);

	g_pFlyCamera = new cBasicFlyCamera();
	g_pFlyCamera->setEyeLocation(g_cameraEye);

	// Initialize day/night cycle
	g_dayNightCycle = new DayNightCycle();
	g_dayNightCycle->setCycleDuration(20.0f); // 20 second full cycle

	// Configure ambient light range (night to day)
	g_dayNightCycle->setAmbientLightRange(
		glm::vec4(0.05f, 0.05f, 0.1f, 1.0f),   // Night - very dark blue
		glm::vec4(0.2f, 0.2f, 0.2f, 1.0f)     // Day - bright ambient
	);

	// Configure spotlight intensity (night to day)
	g_dayNightCycle->setSpotlightIntensityRange(0.3f, 1.0f); // Dimmer at night, bright during day

	// Configure spotlight angles for elliptical shape (night to day)
	g_dayNightCycle->setSpotlightAngleRange(3.0f, 15.0f, 8.0f, 30.0f); // Narrow at night, wide during day

	// Configure spotlight direction for elliptical effect (night to day)
	g_dayNightCycle->setSpotlightDirectionRange(
		glm::vec3(0.0f, 0.0f, -1.0f),  // Night: straight down (circular)
		glm::vec3(0.4f, 0.4f, -0.8f)   // Day: angled (elliptical)
	);

	

	/*setting up shaders for projection*/
	glm::mat4 projection, view;
	GLint projection_location = glGetUniformLocation(program, "mProj");
	GLint view_location = glGetUniformLocation(program, "mView");

	/*setting up shaders for lighting*/
	GLint eyeLocation_UL = glGetUniformLocation(program, "eyeLocation");
	GLint ambientLight_UL = glGetUniformLocation(program, "ambientLight"); // Add ambient light uniform location

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


	while (!glfwWindowShouldClose(window)) {
		// Update day/night cycle
		g_dayNightCycle->update();
		updateSpotlights(); // Update spotlight parameters
		updateFlameScales();
		//loadLights(program);

		// Get camera position from the fly camera (this is the important part!)
		glm::vec3 current_eye_location = g_pFlyCamera->getEyeLocation();

		/*camera position in title bar*/
		std::ostringstream titleStream;

		titleStream << "camera : (" << current_eye_location.x << ", " << current_eye_location.y << ", " << current_eye_location.z << ")		"
			"target : (" << cameraTarget.x << ", " << cameraTarget.y << ", " << cameraTarget.z << ")"
			<< " | Day/Night: " << (g_dayNightCycle->isRunning() ? "ON" : "OFF")
			<< " Phase: " << std::fixed << std::setprecision(2) << g_dayNightCycle->getCyclePhase();
		glfwSetWindowTitle(window, titleStream.str().c_str());

		/*creating / assigning window*/
		float ratio;
		int width, height;

		glfwGetFramebufferSize(window, &width, &height);
		ratio = width / (float)height;
		glViewport(0, 0, width, height);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glUseProgram(program);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		projection = glm::perspective(glm::radians(45.0f), ratio, 10.0f, 1000000.0f);

		glm::vec3 upVector = glm::vec3(0.0f, 0.0f, 1.0f);
		view = glm::lookAt(g_pFlyCamera->getEyeLocation(), g_pFlyCamera->getTargetLocation(), upVector);

		/*updating shaders for projection*/
		glUniformMatrix4fv(projection_location, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(view_location, 1, GL_FALSE, glm::value_ptr(view));

		/*updating shaders for lighting*/
		glUniform3f(eyeLocation_UL, current_eye_location.x, current_eye_location.y, current_eye_location.z);

		// Update ambient light from day/night cycle
		glm::vec4 ambientLight = g_dayNightCycle->getAmbientLight();
		glUniform4f(ambientLight_UL, ambientLight.r, ambientLight.g, ambientLight.b, ambientLight.a);

		lightManager->UpdateShaderUniforms(program);

		/*draw models*/
		for (meshObject& obj : allMeshTransforms) {
			drawMesh(&obj, program);
		}
		//drawSkyBox(program, skyBox);
		/*transperancy*/
		glEnable(GL_BLEND);
		glDepthMask(GL_FALSE);
		drawTransperant(program, 0.5f, true);
		drawTransperant(program, 0.4f, false);
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);

		glfwSwapBuffers(window);
		glfwPollEvents();

		// Keep the async keyboard handling for smooth WASD movement
		handleKeyboardAsync(window);
		handleMouseAsync(window);
	}

	// Cleanup
	delete g_dayNightCycle;

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}