#include "keyCallBack.h"
#include <iostream>
#include "transforms.h"

EditMode g_currentEditMode = EDIT_POSITION;

void key_call_back(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    try {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        {
            std::cout << "Escape pressed - closing window" << std::endl;
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            return;
        }

        // Only handle key PRESS events, not release or repeat
        if (action == GLFW_PRESS)
        {
            switch (key)
            {
            case GLFW_KEY_T:
                if (g_dayNightCycle) {
                    g_dayNightCycle->toggleCycle();
                    std::cout << "Day/Night cycle " << (g_dayNightCycle->isRunning() ? "started" : "stopped") << std::endl;
                }
                else {
                    std::cout << "ERROR: g_dayNightCycle is null!" << std::endl;
                }
                break;
            case GLFW_KEY_1:
                g_cameraEye = glm::vec3(20, -8740, 20380);
                cameraTarget = glm::vec3(0, -2400, -58320);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_2:
                g_cameraEye = glm::vec3(-3260, -2380, 420);
                cameraTarget = glm::vec3(-3280, 3960, -840);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_3:
                g_cameraEye = glm::vec3(-480, -11260, 200);
                cameraTarget = glm::vec3(-1184.1, -12306.1, 0);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_4:
                g_cameraEye = glm::vec3(-2180, -9260, 600);
                cameraTarget = glm::vec3(-221.548, -8184.16, 42.0279);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_5:
                g_cameraEye = glm::vec3(-80, -12360, 400);
                cameraTarget = glm::vec3(-1087.71, -11039.6, 0);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_6:
                g_cameraEye = glm::vec3(-2480, -8260, 800);
                cameraTarget = glm::vec3(-1261.6, -9216.74, 206.79);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            case GLFW_KEY_7:
                g_cameraEye = glm::vec3(-2080, -660, 300);
                cameraTarget = glm::vec3(-2750.4, -96.0462, 387.113);
                if (g_pFlyCamera) g_pFlyCamera->setEyeLocation(g_cameraEye);
                break;
            }
        }
    }
    catch (...) {
        std::cout << "UNKNOWN ERROR in key_callback!" << std::endl;
    }
}