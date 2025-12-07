#pragma once
#include <Node.h>
#include <Topology/TriangleSet.h>

#include <GLPointVisualModule.h>
#include <GLWireframeVisualModule.h>
#include <GLSurfaceVisualModule.h>


using namespace std;
using namespace dyno;

class SurfaceMesh : public Node
{
public:
	SurfaceMesh(std::string obj_path) {

		// geometry
		std::shared_ptr<TriangleSet<DataType3f>> triSet = std::make_shared<TriangleSet<DataType3f>>();
		triSet->loadObjFile(obj_path);
		triSet->update();
		this->stateTriangles()->setDataPtr(triSet);

		//Point visualizer
		auto pointRender = std::make_shared<GLPointVisualModule>();
		pointRender->varBaseColor()->setValue(Color(1.0f, 0.0f, 0.0));
		pointRender->varPointSize()->setValue(0.02f);
		this->stateTriangles()->connect(pointRender->inPointSet());
		this->graphicsPipeline()->pushModule(pointRender);

		//Wireframe visualizer
		auto edgeRender = std::make_shared<GLWireframeVisualModule>();
		edgeRender->varBaseColor()->setValue(Color(0, 1, 0));
		edgeRender->varRenderMode()->getDataPtr()->setCurrentKey(GLWireframeVisualModule::LINE);
		edgeRender->varLineWidth()->setValue(3.f);
		this->stateTriangles()->connect(edgeRender->inEdgeSet());
		this->graphicsPipeline()->pushModule(edgeRender);

		//Triangle visualizer
		auto triRender = std::make_shared<GLSurfaceVisualModule>();
		triRender->varBaseColor()->setValue(Color(0, 0, 1));
		this->stateTriangles()->connect(triRender->inTriangleSet());
		this->graphicsPipeline()->pushModule(triRender);
	};

public:
	DEF_INSTANCE_STATE(TriangleSet<DataType3f>, Triangles, "Topology");
};
