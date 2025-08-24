#pragma once

#include "TextureManager/LoadTextures.h"
#include "VAOmanager/meshObject.h"
#include "TextureManager/cBasicTextureManager.h"
#include "FlyCamera/cBasicFlyCamera.h"

extern cBasicTextureManager* g_pTextManager;
extern cBasicFlyCamera* g_pFlyCamera;
extern std::vector<meshObject> allMeshTransforms;

meshObject* loadSkyBox();
void drawSkyBox(GLint program, meshObject* pSkyBoxMesh);
