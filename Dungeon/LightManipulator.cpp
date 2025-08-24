#include "LightManipulator.h"
#include  "transforms.h"
#include "../Utils/Util.h"
#include <GLFW/glfw3.h>

// Add the day/night cycle declaration
//extern DayNightCycle* g_dayNightCycle;

void loadLights(GLint program) {
	lightManager = new cLightManager();
	lightManager->GetUniformLocations(program);

	// Initialize the sun light at index 0 (but keep it turned off initially)
	lightManager->theLights[0].position = glm::vec4(0.0f, 0.0f, 5000.0f, 1.0f);
	lightManager->theLights[0].diffuse = glm::vec4(1.0f, 1.0f, 0.9f, 1.0f);
	lightManager->theLights[0].specular = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	lightManager->theLights[0].atten = glm::vec4(1.0f, 0.0f, 0.0f, 10000.0f);
	lightManager->theLights[0].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
	lightManager->theLights[0].param1 = glm::vec4(1.0f, 30.0f, 45.0f, 1.0f);
	lightManager->theLights[0].param2.x = 0.0f; // Keep sun turned off
	lightManager->theLights[0].name = "sun";

	// Process the illuminate objects starting from index 1
	for (size_t i = 0; i < allIlluminates.size(); i++)
	{
		int lightIndex = i + 1; // Skip index 0 (sun light)
		if (lightIndex >= 120) break; // Don't exceed max lights

		if (allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Prop_Barrel_01.ply") {
			lightManager->theLights[lightIndex].position = glm::vec4(allIlluminates[i].position.x - 500, allIlluminates[i].position.y,
				allIlluminates[i].position.z + 1000.0f, 1.0f);

			lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
			lightManager->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
			lightManager->theLights[lightIndex].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
			lightManager->theLights[lightIndex].atten = glm::vec4(1.0f, 0.0f, 0.0f, 2000.0f);

			// SPOTLIGHT PARAMETERS - will be modified by day/night cycle
			lightManager->theLights[lightIndex].param1 = glm::vec4(1.0f, 30.0f, 40.0f, 1.0f);
			lightManager->theLights[lightIndex].param2.x = 1.0f; // Turn on
			lightManager->theLights[lightIndex].name = "spotlight"; // Set name for identification
		}
		else if (allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Prop_Skeleton_Shackle_01.ply") {
			lightManager->theLights[lightIndex].position = glm::vec4(allIlluminates[i].position.x, allIlluminates[i].position.y,
				allIlluminates[i].position.z + 1000.0f, 1.0f);

			lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
			lightManager->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
			lightManager->theLights[lightIndex].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
			lightManager->theLights[lightIndex].atten = glm::vec4(1.0f, 0.0f, 0.0f, 2000.0f);

			// SPOTLIGHT PARAMETERS - will be modified by day/night cycle
			lightManager->theLights[lightIndex].param1 = glm::vec4(1.0f, 10.0f, 30.0f, 1.0f);
			lightManager->theLights[lightIndex].param2.x = 1.0f; // Turn on
			lightManager->theLights[lightIndex].name = "spotlight"; // Set name for identification
		}
		else if (allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Env_Camp_Well_01.ply") {
			lightManager->theLights[lightIndex].position = glm::vec4(allIlluminates[i].position.x, allIlluminates[i].position.y,
				allIlluminates[i].position.z + 1500.0f, 1.0f);

			lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
			lightManager->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
			lightManager->theLights[lightIndex].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
			lightManager->theLights[lightIndex].atten = glm::vec4(1.0f, 0.0f, 0.0f, 2000.0f);

			// SPOTLIGHT PARAMETERS - will be modified by day/night cycle
			lightManager->theLights[lightIndex].param1 = glm::vec4(1.0f, 3.0f, 15.0f, 1.0f);
			lightManager->theLights[lightIndex].param2.x = 1.0f; // Turn on
			lightManager->theLights[lightIndex].name = "spotlight"; // Set name for identification
		}
		else if (allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Generic_Tree_01.ply" ||
			allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Generic_Tree_03..ply" ||
			allIlluminates[i].modelName == "assets/dungeon_models/Props/SM_Generic_Tree_04.ply") {

			// SPOTLIGHT CONFIGURATION FOR ALL TREES - will be modified by day/night cycle
			lightManager->theLights[lightIndex].position = glm::vec4(allIlluminates[i].position.x, allIlluminates[i].position.y,
				allIlluminates[i].position.z + 1000.0f, 1.0f);

			lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);
			lightManager->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 0.0f);
			lightManager->theLights[lightIndex].direction = glm::vec4(0.0f, 0.0f, -1.0f, 0.0f);
			lightManager->theLights[lightIndex].atten = glm::vec4(1.0f, 0.0f, 0.0f, 2000.0f);

			// SPOTLIGHT PARAMETERS - will be modified by day/night cycle
			lightManager->theLights[lightIndex].param1 = glm::vec4(1.0f, 5.0f, 15.0f, 1.0f);
			lightManager->theLights[lightIndex].param2.x = 1.0f; // Turn on
			lightManager->theLights[lightIndex].name = "spotlight"; // Set name for identification
		}
		else {
			std::string prop, _name{ allIlluminates[i].modelName };

			prop = extractFolderName(allIlluminates[i].modelName);
			lightManager->theLights[lightIndex].position = glm::vec4(allIlluminates[i].position.x, allIlluminates[i].position.y, allIlluminates[i].position.z, 1.0f);
			if (prop == "flame") {
				std::cout << allIlluminates[i].position.x << allIlluminates[i].position.y << allIlluminates[i].position.z << std::endl;
				lightManager->theLights[lightIndex].diffuse = glm::vec4(0.886f, 0.502f, 0.184f, 1.0f);
				lightManager->theLights[lightIndex].atten = glm::vec4(0.0f, 0.001f, 0.0001f, 1.0f);
				lightManager->theLights[lightIndex].name = prop;
			}
			else {
				if (allIlluminates[i].modelName == "assets/dungeon_models/Crystals/SM_Env_Crystals_Cluster_Large_01.ply")
					lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.0f, 1.9f, 1.0f);
				else if (allIlluminates[i].modelName == "assets/dungeon_models/Crystals/SM_Env_Crystals_Cluster_Large_02.ply")
					lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.0f, 1.9f, 1.0f);
				else if (allIlluminates[i].modelName == "assets/dungeon_models/Crystals/SM_Env_Crystals_Cluster_Large_03.ply")
					lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.0f, 1.9f, 1.0f);
				else if (allIlluminates[i].modelName == "assets/dungeon_models/Crystals/SM_Env_Crystals_Cluster_Large_04.ply")
					lightManager->theLights[lightIndex].diffuse = glm::vec4(1.0f, 0.0f, 1.9f, 1.0f);
				else
					lightManager->theLights[lightIndex].diffuse = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
				lightManager->theLights[lightIndex].atten = glm::vec4(0.0f, 0.001f, 0.0001f, 1.0f);
			}
			lightManager->theLights[lightIndex].specular = glm::vec4(0.0f, 0.0f, 0.0f, 10000.0f);
			lightManager->theLights[lightIndex].param1.x = 0.0f; // Point light
			lightManager->theLights[lightIndex].param2.x = 1.0f; // Turn on
		}
	}
}

void updateSpotlights() {
	if (g_dayNightCycle && lightManager) {
		// Get current day/night cycle values
		float intensity = g_dayNightCycle->getSpotlightIntensity();
		float innerAngle = g_dayNightCycle->getSpotlightInnerAngle();
		float outerAngle = g_dayNightCycle->getSpotlightOuterAngle();
		glm::vec3 directionOffset = g_dayNightCycle->getSpotlightDirectionOffset();

		// Update all spotlights (trees, barrels, etc.)
		// Start from index 1 to skip the sun light at index 0
		for (size_t i = 1; i < 120; i++) {
			// Only update spotlights (param1.x == 1.0f), not point lights or flames
			if (lightManager->theLights[i].param1.x == 1.0f &&
				lightManager->theLights[i].name == "spotlight" &&
				lightManager->theLights[i].param2.x == 1.0f) { // Make sure light is on

				// Store original diffuse color (we need to store this somewhere to avoid cumulative changes)
				// For now, we'll calculate based on the warm halogen color
				glm::vec4 baseDiffuse = glm::vec4(1.0f, 0.94f, 0.87f, 1.0f);

				// Adjust intensity while preserving color
				lightManager->theLights[i].diffuse = glm::vec4(
					baseDiffuse.r * intensity,
					baseDiffuse.g * intensity,
					baseDiffuse.b * intensity,
					baseDiffuse.a
				);

				// Update spotlight angles for elliptical shape
				lightManager->theLights[i].param1.y = innerAngle; // Inner angle
				lightManager->theLights[i].param1.z = outerAngle; // Outer angle

				// Update direction for elliptical/angled effect
				// Normalize the direction offset and apply it
				glm::vec3 normalizedOffset = glm::normalize(directionOffset);
				lightManager->theLights[i].direction = glm::vec4(normalizedOffset, 0.0f);
			}
		}
	}
}