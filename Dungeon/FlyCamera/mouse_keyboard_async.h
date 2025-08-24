#pragma once

#include "../globalOpenGL.h"
#include "cBasicFlyCamera.h"

#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <iostream>

extern cBasicFlyCamera* g_pFlyCamera;

bool isShiftDown(GLFWwindow* window);
bool isControlDown(GLFWwindow* window);
inline bool isAltDown(GLFWwindow* window);
bool areAllModifiersUp(GLFWwindow* window);
// Set the callbacks for the mouse
// https://www.glfw.org/docs/3.3/input_guide.html#input_mouse
// Set with glfwSetCursorPosCallback(window, cursor_position_callback);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
// Set with glfwSetCursorEnterCallback(window, cursor_enter_callback);
void cursor_enter_callback(GLFWwindow* window, int entered);
// Set with glfwSetMouseButtonCallback(window, mouse_button_callback);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
// Set with glfwSetScrollCallback(window, scroll_callback);
//void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

// In the mouse_keyboard_async.cpp file:
void handleKeyboardAsync(GLFWwindow* window);
void handleMouseAsync(GLFWwindow* window);