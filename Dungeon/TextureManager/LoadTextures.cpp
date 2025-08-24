#include "LoadTextures.h"


void loadAllTextures() {
	//Dungeons_2_Texture_01_A.bmp
    std::vector<std::string>loaded;
    try {
        g_pTextManager->SetBasePath("assets/dungeon_models/Textures");
        for (std::pair <std::string, std::string> txt : txt_map) {
            //std::cout << txt.second << std::endl;
            if (std::find(loaded.begin(), loaded.end(), txt.second) != loaded.end())continue;
            else{
                if (!g_pTextManager->Create2DTextureFromBMPFile(txt.second, true))
                {
                    std::cout << txt.second << " unable to find " << std::endl;
                }
                else {
                    loaded.push_back(txt.second);
                }
            }
        }
    }
    catch (...) { std::cout << "There is a problem with the textures" << std::endl; }
}