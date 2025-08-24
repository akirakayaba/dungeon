#include "cLightManager.h"
#include <iostream>
#include "../Utils/util.h"

cLight::cLight()
{
    this->name = "";
    this->position = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    this->diffuse = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    this->specular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    this->atten = glm::vec4(0.0f, 0.01f, 0.01f, 1.0f);
    // For spot lights
    this->direction = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    this->param1.x = 0.0f;	// Point light 
    // If it's a spot light, these will be looked at
    this->param1.y = 0.0f;	// Inner angle
    this->param1.z = 0.0f;	// outer angle

    this->param2.x = 0.0f;	// Off 
    // 
}

void cLightManager::GetUniformLocations(GLuint shaderProgram)
{
    for (size_t i = 0; i < NUMBEROFLIGHTS; i++)
    {
        std::string position{ "theLights[" + std::to_string(i) + "]" };
        this->theLights[i].position_UL = glGetUniformLocation(shaderProgram, (position + ".position").c_str());
        this->theLights[i].diffuse_UL = glGetUniformLocation(shaderProgram, (position + ".diffuse").c_str());
        this->theLights[i].specular_UL = glGetUniformLocation(shaderProgram, (position + ".specular").c_str());
        this->theLights[i].atten_UL = glGetUniformLocation(shaderProgram, (position + ".atten").c_str());
        this->theLights[i].direction_UL = glGetUniformLocation(shaderProgram, (position + ".direction").c_str());
        this->theLights[i].param1_UL = glGetUniformLocation(shaderProgram, (position + ".param1").c_str());
        this->theLights[i].param2_UL = glGetUniformLocation(shaderProgram, (position + ".param2").c_str());
    }


}

void cLightManager::UpdateShaderUniforms(GLuint shaderProgram)
{
    for (unsigned int index = 0; index != cLightManager::NUMBEROFLIGHTS; index++)
    {
        glm::vec4 finalDiffuse = this->theLights[index].diffuse;
        if (this->theLights[index].name == "flame") finalDiffuse *= getRandomBetween(-0.0001f, 1.0f);

        glUniform4f(this->theLights[index].diffuse_UL,
            finalDiffuse.r,
            finalDiffuse.g,
            finalDiffuse.b,
            finalDiffuse.a);

        //glUniform4f(this->theLights[index].diffuse_UL,		// Uniform location
        //    this->theLights[index].diffuse.r,
        //    this->theLights[index].diffuse.g,
        //    this->theLights[index].diffuse.b,
        //    this->theLights[index].diffuse.a);

        //glUniform4f(this->theLights[index].atten_UL,		// Uniform location
        //    this->theLights[index].atten.r,
        //    this->theLights[index].atten.g,
        //    this->theLights[index].atten.b,
        //    this->theLights[index].atten.a);

        glUniform4f(this->theLights[index].position_UL,
            this->theLights[index].position.x,
            this->theLights[index].position.y,
            this->theLights[index].position.z,
            this->theLights[index].position.w);

        glUniform4f(this->theLights[index].specular_UL,
            this->theLights[index].specular.r,
            this->theLights[index].specular.g,
            this->theLights[index].specular.b,
            this->theLights[index].specular.a);

        glUniform4f(this->theLights[index].atten_UL,
            this->theLights[index].atten.r,
            this->theLights[index].atten.g,
            this->theLights[index].atten.b,
            this->theLights[index].atten.a);

        glUniform4f(this->theLights[index].direction_UL,
            this->theLights[index].direction.r,
            this->theLights[index].direction.g,
            this->theLights[index].direction.b,
            this->theLights[index].direction.a);

        glUniform4f(this->theLights[index].param1_UL,
            this->theLights[index].param1.x,
            this->theLights[index].param1.y,
            this->theLights[index].param1.z,
            this->theLights[index].param1.w);

        glUniform4f(this->theLights[index].param2_UL,
            this->theLights[index].param2.x,
            this->theLights[index].param2.y,
            this->theLights[index].param2.z,
            this->theLights[index].param2.w);
    }
}
