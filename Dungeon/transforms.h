#pragma once
#include "VAOmanager/meshObject.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <glad/glad.h>
#include "VAOmanager/cVAOManager.h"

extern std::vector<meshObject> allMeshTransforms;
extern std::map < std::string, int> allMeshRepeats;
extern std::vector<meshObject> allIlluminates;	
extern std::vector<meshObject> transp_objs;
extern std::vector<meshObject>o_transp_objs;

extern cVAOManager* meshManager;
void updateFlameScales();
void loadTransforms(std::string filename);
void loadTransformsIntoVAO(GLuint program, bool hasColors, bool hasNormals);