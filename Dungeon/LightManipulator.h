#pragma once
#include "LightManager/cLightManager.h"
#include "VAOmanager/meshObject.h"

#include <glad/glad.h>
#include "DayNightCycle.h"

extern cLightManager* lightManager;
extern glm::vec4 celestial_one;
extern std::vector<meshObject> allIlluminates;
extern DayNightCycle* g_dayNightCycle;

void loadLights(GLint program);
void updateSpotlights();
