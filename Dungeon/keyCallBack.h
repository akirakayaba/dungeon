#pragma once
#include "VAOmanager/meshObject.h"
#include "../VAOmanager/meshObject.h"
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include <glm/ext/vector_float3.hpp>
#include "FlyCamera/cBasicFlyCamera.h"
#include <vector>
#include "DayNightCycle.h"


/*constants*/
const float camera_speed = 0.1f;
const float target_speed = 0.1f;
/*extern variables*/
extern glm::vec3 g_cameraEye;
extern glm::vec3 cameraTarget;
extern glm::vec4 celestial_one;

const float EDIT_SPEED = 10.0f;
const float ROTATION_SPEED = 10.0f;
const float SCALE_SPEED = 0.1f;

extern std::vector<meshObject> allMeshTransforms;
/*edit mode variabels*/
enum EditMode { EDIT_POSITION, EDIT_ORIENTATION, EDIT_SCALE };
extern EditMode g_currentEditMode;
extern size_t g_selectedModelIndex;

// Add these extern declarations for the fly camera
extern class cBasicFlyCamera* g_pFlyCamera;
extern DayNightCycle* g_dayNightCycle;
// Add these function declarations that are used in keyCallBack.cpp
bool isShiftDown(GLFWwindow* window);
bool isControlDown(GLFWwindow* window);
bool isAltDown(GLFWwindow* window);

//void key_call_back(GLFWwindow* window, int key, int scancode, int action, int mods);
void key_call_back(GLFWwindow* window, int key, int scancode, int action, int mods);