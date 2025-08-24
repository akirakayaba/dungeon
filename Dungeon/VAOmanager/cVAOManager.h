#ifndef _cVAOManager_HG_
#define _cVAOManager_HG_

// Will load the models and place them 
// into the vertex and index buffers to be drawn

#include <string>
#include <glad/glad.h>    // or <GL/glew.h> if using GLEW
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp> // for glm::value_ptr
#include <map>
#include <glm/gtc/type_ptr.hpp>

inline std::string stringSlicer(std::string _string) {
	size_t dot_p = _string.find_last_of('.');
	if (dot_p != std::string::npos) return _string.substr(0, dot_p) + ".bmp";
	return "cannot slice";
};
// The vertex structure, as it is in the SHADER (on the GPU)
// This is also called the 'vertex layout'. 
// This means that if the shader vertex layout changed, this
//  vertex structure will also need to change (usually). 
struct sVert
{
	float x, y, z, w;       // Position (w=1.0 for points)
	float r, g, b, a;       // Color (a=1.0 for opaque)
	float nx, ny, nz, nw;   // Normal vector (nw=0.0 for vectors)
	float u, v;
};

extern std::map<std::string, std::string> txt_map;
// This represents a single mesh (3D object) structure in 'indexed' format. 
// Its layout is set up to match how the GPU sees the mesh, rather
//  than how the file was, etc. 
// It's also storing the infomation that we need to tell the GPU
//  which model we want to draw. 
struct sModelDrawInfo
{
	sModelDrawInfo(); 

	std::string meshName;

	unsigned int VAO_ID;

	unsigned int VertexBufferID;
	unsigned int VertexBuffer_Start_Index;
	unsigned int numberOfVertices;

	unsigned int IndexBufferID;
	unsigned int IndexBuffer_Start_Index;
	unsigned int numberOfIndices;
	unsigned int numberOfTriangles;

	// The "local" (i.e. "CPU side" temporary array)
	sVert* pVertices;	//  = 0;
	// The index buffer (CPU side)
	unsigned int* pIndices;
};


class cVAOManager
{
public:
	/*here colors means rgba not rgb*/
	bool LoadModelIntoVAO(std::string fileName, 
						  sModelDrawInfo &drawInfo, 
						  unsigned int shaderProgramID, 
						  bool hasNormals = false, bool hasColors = false);

	// We don't want to return an int, likely
	bool FindDrawInfoByModelName(std::string filename,
								 sModelDrawInfo &drawInfo);		

	std::string getLastError(bool bAndClear = true);
	inline void setBool(GLint programID, const std::string& name, bool value) {
		glUniform1i(glGetUniformLocation(programID, name.c_str()), (int)value);
	}

	inline void setVec3(GLint programID, const std::string& name, const glm::vec3& vec) {
		glUniform3fv(glGetUniformLocation(programID, name.c_str()), 1, glm::value_ptr(vec));
	}

private:

	std::map< std::string /*model name*/,
		      sModelDrawInfo /* info needed to draw*/ >
		m_map_ModelName_to_VAOID;

	// Loads the ply model file into a temporary array
	bool m_LoadTheModel( std::string fileName, 
						 sModelDrawInfo &drawInfo,
						 bool hasNormals, bool hasColors);

	std::string m_lastErrorString;
	void m_AppendTextToLastError(std::string text, bool addNewLineBefore = true);
};

#endif	// _cVAOManager_HG_
