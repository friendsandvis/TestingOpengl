#include"BasicModelManager.h"
#include<glad/glad.h>

float triangleVerticies_ndc[] =
{
	1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//right bottom
	-1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//left bottom
	0.0f,1.0f,0.0f,0.0f,0.0f,1.0f  //top
};
void BasicModelManager::InitTriangleModel(Model& outModel)
{
	outModel.Init();
	outModel.SetVertexVersion(VertexVersion::VERTEXVERSION1);
	outModel.InitVertexData(triangleVerticies_ndc, sizeof(triangleVerticies_ndc) / sizeof(float));
	outModel.InitVAO();
	
}