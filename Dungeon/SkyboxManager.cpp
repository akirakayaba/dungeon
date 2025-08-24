#include "SkyboxManager.h"

meshObject* loadSkyBox() {
    std::string error{ "" };
    try {
        glGetError(); // Clear any existing errors

        // FIX 1: Set the correct texture path
        g_pTextManager->SetBasePath("assets/dungeon_models/Textures");

        if (!g_pTextManager->CreateCubeTextureFromBMPFiles("Space",
            "SpaceBox_right1_posX.bmp", "SpaceBox_left2_negX.bmp",
            "SpaceBox_top3_posY.bmp", "SpaceBox_bottom4_negY.bmp",
            "SpaceBox_front5_posZ.bmp", "SpaceBox_back6_negZ.bmp",
            true, error))
        {
            std::cout << "Didn't load Space texture because: " << error << std::endl;
        }

        GLenum glError = glGetError();
        if (glError != GL_NO_ERROR) {
            std::cout << "OpenGL error after skybox loading: " << glError << std::endl;
        }

        // Reset state
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    catch (...) {
        std::cerr << "Exception during skybox loading: " << error << std::endl;
        // Reset state even on exception
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    meshObject* pSkyBoxMesh = new meshObject();
    pSkyBoxMesh->modelName = "skybox_mesh";
    pSkyBoxMesh->meshFileName = "assets/dungeon_models/Isoshphere_smooth_xyz_n_rgba_uv.ply";
    pSkyBoxMesh->scale = glm::vec3(500.0f);

    // FIX 2: DON'T add skybox to regular mesh transforms
    // allMeshTransforms.push_back(*pSkyBoxMesh);  // Remove this line!

    return pSkyBoxMesh;
}

void drawSkyBox(GLint program, meshObject* pSkyBoxMesh) {
    if (pSkyBoxMesh == NULL) {
        return; // Early return if no skybox mesh
    }

    // FIX 3: Disable depth writing for skybox (but keep depth testing)
    glDepthMask(GL_FALSE);

    // FIX 4: Set depth function to less-equal so skybox renders at far plane
    glDepthFunc(GL_LEQUAL);

    GLint bIsSkyboxObject_UL = glGetUniformLocation(program, "bIsSkyboxObject");
    glUniform1f(bIsSkyboxObject_UL, (GLfloat)GL_TRUE);

    // Move skybox to camera position (this part is correct)
    pSkyBoxMesh->position = g_pFlyCamera->getEyeLocation();

    // Bind the skybox texture
    GLuint skyBoxTexture_ID = g_pTextManager->getTextureIDFromName("Space");
    glActiveTexture(GL_TEXTURE20);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyBoxTexture_ID);

    GLint skyboxCubeTexture_UL = glGetUniformLocation(program, "skyboxCubeTexture");
    glUniform1i(skyboxCubeTexture_UL, 20);

    // Draw the skybox
    drawMesh(pSkyBoxMesh, program);

    // FIX 5: Restore original OpenGL state
    glUniform1f(bIsSkyboxObject_UL, (GLfloat)GL_FALSE);
    glDepthFunc(GL_LESS);     // Restore original depth function
    glDepthMask(GL_TRUE);     // Re-enable depth writing
}