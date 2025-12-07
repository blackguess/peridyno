#pragma once
#include<memory>
#include <SceneGraph.h>
#include <tinyxml/tinyxml2.h>
#include "SurfaceMesh.h"

using namespace std;
using namespace dyno;

// Helper function: parse string attribute
std::string parseStringAttribute(tinyxml2::XMLElement* element, const std::string& name, const std::string& defaultValue = "") {
    const char* value = element->Attribute(name.c_str());
    return value ? value : defaultValue;
}

// Helper function: parse integer attribute
int parseIntAttribute(tinyxml2::XMLElement* element, const std::string& name, int defaultValue = 0) {
    int value = defaultValue;
    element->QueryIntAttribute(name.c_str(), &value);
    return value;
}

// Helper function: parse float attribute
float parseFloatAttribute(tinyxml2::XMLElement* element, const std::string& name, float defaultValue = 0.0f) {
    float value = defaultValue;
    element->QueryFloatAttribute(name.c_str(), &value);
    return value;
}

// Helper function: parse color value
std::vector<float> parseColorValue(const std::string& colorStr) {
    std::vector<float> color;
    std::istringstream iss(colorStr);
    float component;
    while (iss >> component) {
        color.push_back(component);
    }
    return color;
}

// Helper function: parse float list
std::vector<float> parseFloatList(const std::string& listStr) {
    std::vector<float> values;
    std::istringstream iss(listStr);
    float value;
    while (iss >> value) {
        values.push_back(value);
    }
    return values;
}


class SceneLoader
{
public:
	std::shared_ptr<SceneGraph> LoadScene(std::string scene_path)
	{
		std::shared_ptr<SceneGraph> scn = std::make_shared<SceneGraph>();

		std::string res_root = scene_path.substr(0, scene_path.rfind('/'));
		tinyxml2::XMLDocument doc;
		tinyxml2::XMLError error = doc.LoadFile(scene_path.c_str());
		if (error != tinyxml2::XML_SUCCESS) {
			std::cerr << "Failed to load XML file: " << scene_path << std::endl;
			std::cerr << "Error code: " << error << std::endl;
			return nullptr;
		}
		tinyxml2::XMLElement* sceneElement = doc.FirstChildElement("scene");
		if (!sceneElement) {
			std::cerr << "No scene element found in XML file" << std::endl;
			return nullptr;
		}

        for (tinyxml2::XMLElement* meshElement = sceneElement->FirstChildElement("mesh");
            meshElement;
            meshElement = meshElement->NextSiblingElement("mesh")) {

            std::string meshType = parseStringAttribute(meshElement, "type");

            if (meshType == "obj") {
                // 查找文件名
                std::string filename;
                for (tinyxml2::XMLElement* param = meshElement->FirstChildElement(); param; param = param->NextSiblingElement()) {
                    if (param->Name() == std::string("string") && parseStringAttribute(param, "name") == "filename") {
                        filename = parseStringAttribute(param, "value");
                        break;
                    }
                }

                if (!filename.empty()) {
                    std::string complete_path = res_root + "/" + filename;
                    std::shared_ptr<SurfaceMesh> ptr = std::make_shared<SurfaceMesh>(complete_path);
                    scn->addNode(ptr);
                }
            }
        }
		return scn;
	}
};

