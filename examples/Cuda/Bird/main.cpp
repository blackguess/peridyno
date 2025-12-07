#include <GlfwApp.h>
#include <SceneGraph.h>
#include <tinyxml/tinyxml2.h>
#include "world/SceneLoader.h"

using namespace std;
using namespace dyno;

/**
 * @brief This example demonstrates how to define a triangle set for the SurfaceMesh node and use rendering modules for visualization
 *
 */


int main()
{
	GlfwApp app;
	SceneLoader sceneLoader;
	std::string scene_path = "C:/workspace/peridyno/data/scene/scenes/pa5/cbox/cbox_ems.xml";
	app.setSceneGraph(sceneLoader.LoadScene(scene_path));
	app.initialize(1280, 768);
	app.mainLoop();

	return 0;
}


