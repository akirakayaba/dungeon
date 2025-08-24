#include "cVAOManager.h"

#include "../GlobalOpenGL.h"

#include <fstream>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <vector>

#include <sstream>
#include <glm/geometric.hpp>

sModelDrawInfo::sModelDrawInfo()
{
	this->VAO_ID = 0;

	this->VertexBufferID = 0;
	this->VertexBuffer_Start_Index = 0;
	this->numberOfVertices = 0;

	this->IndexBufferID = 0;
	this->IndexBuffer_Start_Index = 0;
	this->numberOfIndices = 0;
	this->numberOfTriangles = 0;

	// The "local" (i.e. "CPU side" temporary array)
	this->pVertices = 0;	// or NULL
	this->pIndices = 0;		// or NULL

	// You could store the max and min values of the 
	//  vertices here (determined when you load them):
	glm::vec3 maxValues;
	glm::vec3 minValues;

//	scale = 5.0/maxExtent;		-> 5x5x5
	float maxExtent;

	return;
}


bool cVAOManager::LoadModelIntoVAO(
		std::string fileName, 
		sModelDrawInfo &drawInfo,
	    unsigned int shaderProgramID,
		bool hasNormals, bool hasColors)

{
	drawInfo.meshName = fileName;

	if ( ! this->m_LoadTheModel( fileName, drawInfo , hasNormals, hasColors) )
	{
		this->m_AppendTextToLastError( "Didn't load model", true );
		return false;
	}
	//starts recording inside VAO
	glGenVertexArrays( 1, &(drawInfo.VAO_ID) );
	glBindVertexArray(drawInfo.VAO_ID);

	//VBO
	glGenBuffers(1, &(drawInfo.VertexBufferID) );
	glBindBuffer(GL_ARRAY_BUFFER, drawInfo.VertexBufferID);
	glBufferData( GL_ARRAY_BUFFER, 
				  sizeof(sVert) * drawInfo.numberOfVertices,	
				  (GLvoid*) drawInfo.pVertices,				 
				  GL_STATIC_DRAW );
	//IBP or EBO
	glGenBuffers( 1, &(drawInfo.IndexBufferID) );
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, drawInfo.IndexBufferID);
	glBufferData( GL_ELEMENT_ARRAY_BUFFER,			
	              sizeof( unsigned int ) * drawInfo.numberOfIndices, 
	              (GLvoid*) drawInfo.pIndices,
                  GL_STATIC_DRAW );

	// Set the vertex attributes.
	GLint vpos_location = glGetAttribLocation(shaderProgramID, "vPos");	
	GLint vcol_location = glGetAttribLocation(shaderProgramID, "vCol");	
	GLint vnorm_location = glGetAttribLocation(shaderProgramID, "vNorm");
	GLint vuv_location = glGetAttribLocation(shaderProgramID, "vTextCoords");
	glEnableVertexAttribArray(vpos_location);	
	glVertexAttribPointer(vpos_location, 4,		
		GL_FLOAT, GL_FALSE,
		sizeof(sVert),
		(void*)offsetof(sVert, x));

	glEnableVertexAttribArray(vnorm_location);	
	glVertexAttribPointer(vnorm_location, 4,		
		GL_FLOAT, GL_FALSE,
		sizeof(sVert),
		(void*)offsetof(sVert, nx));

	glEnableVertexAttribArray(vcol_location);	
	glVertexAttribPointer(vcol_location, 4,		
		GL_FLOAT, GL_FALSE,
		sizeof(sVert),
		(void*)offsetof(sVert, r));

	glEnableVertexAttribArray(vuv_location);
	glVertexAttribPointer(
		vuv_location, 2, GL_FLOAT, GL_FALSE,
		sizeof(sVert),
		(void*)offsetof(sVert, u));  //  use offset of u
	// Now that all the parts are set up, set the VAO to zero
	//VAO to zero
	glBindVertexArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	glDisableVertexAttribArray(vpos_location);
	glDisableVertexAttribArray(vcol_location);
	glDisableVertexAttribArray(vnorm_location);
	glDisableVertexAttribArray(vuv_location);

	// Store the draw information into the map
	this->m_map_ModelName_to_VAOID[ drawInfo.meshName ] = drawInfo;

	return true;
}


// We don't want to return an int, likely
bool cVAOManager::FindDrawInfoByModelName(
		std::string filename,
		sModelDrawInfo &drawInfo) 
{
	std::map< std::string /*model name*/,
			sModelDrawInfo /* info needed to draw*/ >::iterator 
		itDrawInfo = this->m_map_ModelName_to_VAOID.find( filename );

	// Find it? 
	if ( itDrawInfo == this->m_map_ModelName_to_VAOID.end() )
	{
		// Nope
		return false;
	}

	// Else we found the thing to draw
	// ...so 'return' that information
	drawInfo = itDrawInfo->second;
	return true;
}


bool cVAOManager::m_LoadTheModel(std::string fileName,
	sModelDrawInfo& drawInfo,
	bool hasNormals,
	bool hasColours)
{
	std::ifstream thePlyFile(fileName.c_str());
	if (!thePlyFile.is_open())
	{
		std::stringstream ssError;
		ssError << "Can't open >" << fileName << "< file." << std::endl;
		this->m_AppendTextToLastError(ssError.str());
		return false;
	}

	std::string temp, _txtname;
	//getting the texure file name from the ply

	while (thePlyFile >> temp)
	{
		if (temp == "TextureFile")
		{
			thePlyFile >> _txtname;
			txt_map.insert({ fileName, stringSlicer(_txtname) });
		}
		else if (temp == "vertex")
		{
			thePlyFile >> drawInfo.numberOfVertices;
		}
		else if (temp == "face")
		{
			thePlyFile >> drawInfo.numberOfTriangles;
		}
		else if (temp == "end_header")
		{
			break;
		}
	}
	struct sVertPly
	{
		glm::vec3 pos;
		glm::vec3 norm;
		glm::vec4 colour;
		glm::vec2 texture;
	};

	std::vector<sVertPly> vecTempPlyVerts;
	sVertPly tempVert;
	
	for (unsigned int index = 0; index != drawInfo.numberOfVertices; index++)
	{
		unsigned int discard;
		thePlyFile >> tempVert.pos.x >> tempVert.pos.y >> tempVert.pos.z;
		if (hasNormals) thePlyFile >> tempVert.norm.x >> tempVert.norm.y >> tempVert.norm.z;

		if (hasColours){
		    thePlyFile 
		    >> tempVert.colour.x >> tempVert.colour.y
		    >> tempVert.colour.z >> tempVert.colour.a;

			// Scale the colour from 0 to 1, instead of 0 to 255
			tempVert.colour.x /= 255.0f;
			tempVert.colour.y /= 255.0f;
			tempVert.colour.z /= 255.0f;
			tempVert.colour.a /= 255.0f;
		}
		//float discardUVu, discardUVv;
		thePlyFile >> tempVert.texture.x >> tempVert.texture.y;
		vecTempPlyVerts.push_back(tempVert);
	}

	drawInfo.pVertices = new sVert[drawInfo.numberOfVertices];

	for (unsigned int index = 0; index != drawInfo.numberOfVertices; index++) {
		drawInfo.pVertices[index].x = vecTempPlyVerts[index].pos.x;
		drawInfo.pVertices[index].y = vecTempPlyVerts[index].pos.y;
		drawInfo.pVertices[index].z = vecTempPlyVerts[index].pos.z;
		drawInfo.pVertices[index].w = 1.0f;

		drawInfo.pVertices[index].nx = 0.0f;
		drawInfo.pVertices[index].ny = 0.0f;
		drawInfo.pVertices[index].nz = 0.0f;
		drawInfo.pVertices[index].nw = 1.0f;

		drawInfo.pVertices[index].r = 0.0f;
		drawInfo.pVertices[index].g = 1.0f;
		drawInfo.pVertices[index].b = 0.0f;
		drawInfo.pVertices[index].a = 1.0f;

		drawInfo.pVertices[index].u = vecTempPlyVerts[index].texture.x;
		drawInfo.pVertices[index].v = vecTempPlyVerts[index].texture.y;
		
	}
	
	if (hasNormals){
		for (unsigned int index = 0; index != drawInfo.numberOfVertices; index++){
			drawInfo.pVertices[index].nx = vecTempPlyVerts[index].norm.x;
			drawInfo.pVertices[index].ny = vecTempPlyVerts[index].norm.y;
			drawInfo.pVertices[index].nz = vecTempPlyVerts[index].norm.z;
			drawInfo.pVertices[index].nw = 1.0f;

		}
	}
	if (hasColours){
		for (unsigned int index = 0; index != drawInfo.numberOfVertices; index++){
			drawInfo.pVertices[index].r = vecTempPlyVerts[index].colour.r;
			drawInfo.pVertices[index].g = vecTempPlyVerts[index].colour.g;
			drawInfo.pVertices[index].b = vecTempPlyVerts[index].colour.b;
			drawInfo.pVertices[index].a = vecTempPlyVerts[index].colour.a;

			
		}
	}
	
	drawInfo.numberOfIndices = drawInfo.numberOfTriangles * 3;
	drawInfo.pIndices = new unsigned int[drawInfo.numberOfIndices];

	unsigned int discard = 0;
	for (unsigned int index = 0; index != drawInfo.numberOfTriangles; index++)
	{
		unsigned int v0, v1, v2;

		thePlyFile >> discard >> v0 >> v1 >> v2;

		drawInfo.pIndices[index * 3 + 0] = v0;
		drawInfo.pIndices[index * 3 + 1] = v1;
		drawInfo.pIndices[index * 3 + 2] = v2;
	}
	return true;
}


std::string cVAOManager::getLastError(bool bAndClear /*=true*/)
{
	std::string theLastError = this->m_lastErrorString;

	if ( bAndClear )
	{
		this->m_lastErrorString = "";
	}

	return theLastError;
}

void cVAOManager::m_AppendTextToLastError(std::string text, bool addNewLineBefore /*=true*/)
{
	std::stringstream ssError;
	ssError << this->m_lastErrorString;

	if ( addNewLineBefore )
	{
		ssError << std::endl;
	}

	ssError << text;

	this->m_lastErrorString = ssError.str();

	return;

}
