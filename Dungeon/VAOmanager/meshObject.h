#pragma once

#include <string>
#include <glm\glm.hpp>
#include <glm\vec3.hpp>
#include <glm\vec4.hpp>
#include <vector>
#include <glad/glad.h>
#include "../TextureManager/cBasicTextureManager.h"

class meshObject {
public:
    meshObject();

    std::string meshFileName;
    std::string modelName;
    glm::vec3 position;
    glm::vec3 orientation; 
    glm::vec3 scale;
    glm::vec3 color;
    bool bIsVisible;
};
extern cBasicTextureManager* g_pTextManager;
extern std::map<std::string, std::string> txt_map;
//size_t g_selectedModelIndex = 0;
void SetUpTexturesForObjetDraw(meshObject* instance, GLint program, std::string tex_name);
void drawMesh(meshObject* object, GLint program);