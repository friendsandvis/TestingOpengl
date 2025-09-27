#include"BasicModelManager.h"
#include<glad/glad.h>

float triangleVerticies_ndc[] =
{
	1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//right bottom
	-1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//left bottom
	0.0f,1.0f,0.0f,0.0f,0.0f,1.0f  // mid top
};
float quadVerticies_ndc_indexrender_VertexV1[] =
{
	1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//right bottom(0)
	-1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//left bottom(1)
	-1.0f,1.0f,0.0f,0.0f,0.0f,1.0f,  // left top(2)
	 1.0f,1.0f,0.0f,0.0f,0.0f,1.0f,  // right top(3)
};
float quadVerticies_ndc_indexrender_VertexV0[] =
{
	1.0f,-1.0f,0.0f, 1.0f,1.0f,//right bottom(0)
	-1.0f,-1.0f,0.0f, 0.0f,1.0f,//left bottom(1)
	-1.0f,1.0f,0.0f,0.0f,0.0f,  // left top(2)
	 1.0f,1.0f,0.0f,1.0f,0.0f,  // right top(3)
};
float quadVerticies_ndc[] =
{
	1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//right bottom
	-1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f,//left bottom
	-1.0f,1.0f,0.0f,0.0f,0.0f,1.0f,  // left top
	-1.0f,1.0f,0.0f,0.0f,0.0f,1.0f,  // left top
	 1.0f,1.0f,0.0f,0.0f,0.0f,1.0f,  // right top
	 1.0f,-1.0f,0.0f, 0.0f,0.0f,1.0f//right bottom
};
unsigned int quadindicies[] =
{
	0, 1,2,
	2, 3, 0

};
void BasicModelManager::InitTriangleModel(Model& outModel)
{
	outModel.Init();
	outModel.SetVertexVersion(VertexVersion::VERTEXVERSION1);
	outModel.InitVertexData(triangleVerticies_ndc, sizeof(triangleVerticies_ndc) / sizeof(float));
	outModel.InitVAO();
	
}
void BasicModelManager::InitPlaneModel(Model& outModel)
{
	outModel.Init(true);
	outModel.SetVertexVersion(VertexVersion::VERTEXVERSION0);
	outModel.InitVertexData(quadVerticies_ndc_indexrender_VertexV0, sizeof(quadVerticies_ndc_indexrender_VertexV0) / sizeof(float));
	outModel.InitIndexData(quadindicies, sizeof(quadindicies) / sizeof(unsigned int));
	outModel.InitVAO();

}