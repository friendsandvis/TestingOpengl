#pragma once
#include"Model.h"
class BasicModelManager
{
public:
	static void InitTriangleModel(Model& outModel);
	static void InitPlaneModel(Model& outModel,bool useNdcSpace = true);
	static void InitCubeModel(Model& outModel,bool useIndexBuffer = false);
};
