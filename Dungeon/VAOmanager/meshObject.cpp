#include "meshObject.h"
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "cVAOManager.h"
#include "../transforms.h"
#include "../Utils/Util.h"

meshObject::meshObject() {

	this->meshFileName = "";
	this->modelName = "";
	this->position = glm::vec3(0.0f);
	this->orientation = glm::vec3(0.0f);
	this->scale = glm::vec3(1.0f);
	this->color = glm::vec3(1.0f);
	this->bIsVisible = true;
}
void SetUpTexturesForObjetDraw(meshObject* instance, GLint program, std::string tex_name)
{
	if (!instance->bIsVisible)
	{
		return;
	}
	//i havnt loaded the png yet
	//Dungeons_2_Texture_01_A.png
	try {
		GLuint txtID00 = g_pTextManager->getTextureIDFromName(tex_name);//name could be diffrent
		if (txtID00 == 0) {
			std::cout << "WARNING: Texture '" << tex_name << "' not found!" << std::endl;
			return;
		}
		//else std::cout << tex_name << std::endl;
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, txtID00);
		GLint textSampler2D_00_UL = glGetUniformLocation(program, "textSampler2D_00");
		glUniform1i(textSampler2D_00_UL, 0);
	}
	catch (...) {
		std::cout << "Exception at SetUpTexturesForObjetDraw()" << std::endl;
	}
}

void drawMesh(meshObject* object, GLint program) {
		GLint model_location = glGetUniformLocation(program, "mModel");
		GLint mModel_InverseTranpose_UL = glGetUniformLocation(program, "mModel_InverseTranpose");
		glm::mat4 model = glm::mat4(1.0f); //for now need to change T~T
		/*transalate : positon */
		model = glm::translate(model, glm::vec3(object->position.x, object->position.y, object->position.z));
		model = glm::rotate(model, glm::radians(object->orientation.z), glm::vec3(0, 0, 1)); // Z
		model = glm::rotate(model, glm::radians(object->orientation.y), glm::vec3(0, 1, 0)); // Y
		model = glm::rotate(model, glm::radians(object->orientation.x), glm::vec3(1, 0, 0)); // X
		/*scale*/
		model = glm::scale(model, glm::vec3(object->scale.x, object->scale.y, object->scale.z));
		glUniformMatrix4fv(model_location, 1, GL_FALSE, glm::value_ptr(model));

		/*individual models normal transpose calculation*/
		glm::mat4 mModel_InverseTranspose = glm::inverse(glm::transpose(model));
		glUniformMatrix4fv(mModel_InverseTranpose_UL, 1, GL_FALSE, glm::value_ptr(mModel_InverseTranspose));
		/*set up textures*/
		std::map<std::string, std::string>::iterator found = txt_map.find(object->modelName);
		//if (found != txt_map.end())std::cout << found->second << std::endl;
		if (found != txt_map.end())SetUpTexturesForObjetDraw(object, program, found->second);
		//else std::cout << object->modelName<< " texture didnt load" << std::endl;
		/*draw model*/
		sModelDrawInfo modelToDraw;
		if (meshManager->FindDrawInfoByModelName(object->modelName, modelToDraw)) {
			bool isEmissive = false;

			// Check if this object is a crystal
			if (extractFolderName(object->modelName) == "Crystal" || extractFolderName(object->modelName) == "flame") {
				isEmissive = true;
				/*the emmisive color is dierectly changed in fragment shader
					why? yes i could have used ovveride colors which was alrteady written
						 but i wanted to know and mess with shaders more
				*/
			}

			// Set emissive uniforms for this object
			meshManager->setBool(program, "isEmissiveObject", isEmissive);
			//meshManager->setVec3(program, "emissiveColor", emissiveColor);
			glBindVertexArray(modelToDraw.VAO_ID);
			glDrawElements(GL_TRIANGLES, modelToDraw.numberOfIndices, GL_UNSIGNED_INT, (void*)0);
			glBindVertexArray(0);
		}
	
}