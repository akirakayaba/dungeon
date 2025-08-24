#pragma once
#include <glad/glad.h>
#include "../VAOmanager/meshObject.h"
#include "../VAOmanager/cVAOManager.h"
#include <vector>
#include "../FlyCamera/cBasicFlyCamera.h"


extern std::vector<meshObject> transp_objs;
extern std::vector<meshObject>o_transp_objs;
extern cBasicFlyCamera* g_pFlyCamera;

void drawTransperant(GLuint program , float transperancy, bool order_indepentant);
