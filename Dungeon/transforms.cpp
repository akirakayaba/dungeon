#include "transforms.h"
#include "VAOmanager/cVAOManager.h"
#include "../Utils/Util.h"
void updateFlameScales() {
	for (meshObject& flame : transp_objs) {
		if(flame.modelName == "assets/dungeon_models/flames/flame_xyz_rgba_n_uv.ply") {
			// Get the same random multiplier used for light flickering
			float flicker = getRandomBetween(0.7f, 1.3f); // More reasonable range for scale
			//cannot determine the longest of the original axis becuase its scaled uniformly
			glm::vec3 originalScale = glm::vec3(3.8486557006835938f);
			//so both horizontal and vertical scaling * random
			flame.scale = glm::vec3(originalScale.x * flicker, originalScale.y , originalScale.z * flicker);

		}
	}
}
void loadTransforms(std::string filename) {
	/*file_path : object_transforms.csv*/
	std::ifstream file(filename);
	std::string line;
	std::string mesh_name{ "" };
	int repeats{ 1 };
	char del;
	int lineNumber = 0;

	while (std::getline(file, line)) {
		lineNumber++;
		try {
			std::stringstream ss(line);
			meshObject object;

			/*extraction
			* file name : SM_Env_Dwarf_Wall_01.001 or SM_Env_Dwarf_Floor_06.ply
			*/
			std::getline(ss, object.meshFileName, ',');
			ss >> object.position.x >> del >> object.position.y >> del >> object.position.z >> del;
			ss >> object.orientation.x >> del >> object.orientation.y >> del >> object.orientation.z >> del;
			ss >> object.scale.x >> del >> object.scale.y >> del >> object.scale.z;

			/*Handle different file name formats
			* Format 1: SM_Env_Dwarf_Wall_01.001 (remove .001)
			* Format 2: SM_Env_Dwarf_Floor_06.ply (remove .ply)
			*/
			std::string _name = object.meshFileName;

			// Remove .ply extension if present
			size_t plyPos = _name.find(".ply");
			if (plyPos != std::string::npos) {
				_name = _name.substr(0, plyPos);  // Fixed: was *name = *name.substr(0, plyPos);
			}
			else {
				// Remove .001 style numbering if present
				size_t dot = _name.find_last_of('.');  // Fixed: was *name.find*last_of('.');
				if (dot != std::string::npos) {
					_name = _name.substr(0, dot);  // Fixed: was *name = *name.substr(0, dot);
				}
			}

			/*Build full path: assets/dungeon_models/Walls/SM_Env_Dwarf_Wall_01.ply*/
			std::string path{ "assets/dungeon_models/" };
			std::string folder{ extractFolderName(_name) + "s/" };
			object.modelName = path + folder + _name + ".ply";
			//std::cout << object.modelName << std::endl;
			//assets/dungeon_models/Props/water_surface.ply
			if (object.modelName == "assets/dungeon_models/Props/water_surface.ply" || folder == "flames/") transp_objs.push_back(object);
			// Add to illumination list if it's a crystal or torch
			if (folder == "Crystals/" || folder == "flames/") {
				if (folder == "Crystals/") {
					//std::cout << object.modelName << std::endl;
					o_transp_objs.push_back(object);
				}
				//std::cout << object.modelName << std::endl;
				allIlluminates.push_back(object);
				
			}
			//if(extractFolderName(_name))
			/*for spotlight*/
			if (object.modelName == "assets/dungeon_models/Props/SM_Generic_Tree_01.ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Generic_Tree_03..ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Generic_Tree_04.ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Env_Tree_Big_01.obj.ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Env_Camp_Well_01.ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Prop_Skeleton_Shackle_01.ply") allIlluminates.push_back(object);
			if (object.modelName == "assets/dungeon_models/Props/SM_Prop_Barrel_01.ply") allIlluminates.push_back(object);
			
			if (!(folder == "Crystals/" || object.modelName == "assets/dungeon_models/Props/water_surface.ply" || folder == "flames/")) allMeshTransforms.push_back(object);

			/*Count repetitions for VAO loading optimization*/
			if (mesh_name != _name) {
				if (!mesh_name.empty()) {
					allMeshRepeats.insert({ mesh_name, repeats });
				}
				repeats = 1;
				mesh_name = _name;
			}
			else {
				repeats++;
			}
		}
		catch (const std::exception& e) {
			std::cout << "Exception on line " << lineNumber << ": " << e.what() << std::endl;
			std::cout << "Line content: " << line << std::endl;
			continue; // Skip this line and continue processing
		}
		catch (...) {
			std::cout << "Unknown exception on line " << lineNumber << std::endl;
			std::cout << "Line content: " << line << std::endl;
			continue; // Skip this line and continue processing
		}
	}

	// Don't forget the last mesh
	if (!mesh_name.empty()) {
		allMeshRepeats.insert({ mesh_name, repeats });
	}
}

void loadTransformsIntoVAO(GLuint program, bool hasColors, bool hasNormals) {
	/*Initialize the models*/
	meshManager = new cVAOManager();

	for (std::pair<const std::string, int>& pair : allMeshRepeats) {
		std::string path{ "assets/dungeon_models/" };
		std::string folder{ extractFolderName(pair.first) + "s/" };
		std::string model_name{ path + folder + pair.first + ".ply" };

		sModelDrawInfo modelInfo;
		if (meshManager->LoadModelIntoVAO(model_name, modelInfo, program, hasColors, hasNormals)) {
			/*std::cout << model_name << " loaded successfully" << std::endl;*/
		}
		else {
			/*std::cout << model_name << " failed to load model" << std::endl;*/
		}
	}
	/*sModelDrawInfo modelInfo;
	if (!meshManager->LoadModelIntoVAO("assets/dungeon_models/Isoshphere_smooth_xyz_n_rgba_uv.ply", modelInfo, program, hasColors, hasNormals))
		std::cout << "debug sphere didnt load" << std::endl;
	else std::cout << "debug sphere loaded" << std::endl;*/
}