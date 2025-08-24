#include "util.h"
#include <vector>
#include <random>
#include <chrono>
#include <glm/common.hpp>


std::string extractFolderName(const std::string& input) {
	std::vector<std::string> keywords = { "Wall", "Floor", "Crystal", "Torch" , "flame"};
	for (const std::string& word : keywords) {
		if (input.find(word) != std::string::npos) {
			return word;
		}
	}
	return "Prop"; // if no keyword is found
}

float getRandomBetween(float from, float too) {
	static std::mt19937 rng(static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count()));
	static std::uniform_real_distribution<float> flickerDist(from, too);

	return flickerDist(rng);
}