#include "TransperancyManager.h"
#include <algorithm>

void drawTransperant(GLuint program, float transperancy, bool order_independent) {
	float OT = 1.0f;
	if (order_independent) {
		std::sort(o_transp_objs.begin(), o_transp_objs.end(),[](const meshObject a, const meshObject b)
			{
				// compute squared distance (avoids sqrt for efficiency)
				float distA = glm::distance(a.position, g_pFlyCamera->getEyeLocation());
				float distB = glm::distance(b.position, g_pFlyCamera->getEyeLocation());

				// far to near (descending order)
				return distA > distB;
		});
		//setBool(program, "doesGlow", true);
		for (meshObject obj : o_transp_objs) {

				GLint transparency_UL = glGetUniformLocation(program, "alpha_transparency");
				OT -= 1.0 / (o_transp_objs.size()*1.5);
				glUniform1f(transparency_UL, OT);

				drawMesh(&obj, program);
				glUniform1f(transparency_UL, 1.0f);
		}
		//setBool(program, "doesGlow", false);
	}

	else{
		for (meshObject obj : transp_objs) {
				GLint transparency_UL = glGetUniformLocation(program, "alpha_transparency");
				glUniform1f(transparency_UL, transperancy);

				drawMesh(&obj, program);
				glUniform1f(transparency_UL, 1.0f);
		}
	}
}