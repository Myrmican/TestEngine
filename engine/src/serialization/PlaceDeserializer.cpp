#include <serialization/PlaceDeserializer.h>
#include <datamodel/Service.h>
#include <datamodel/Instance.h>
#include <datamodel/DataModel.h>
#include <core/Reflection.h>
#include <Engine.h>
#include <pugixml.hpp>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;
using namespace nlohmann::literals;

json load_import_map(const std::filesystem::path& path) {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open JSON file: " + path.string());
	}
	return json::parse(file);
}

json rbx_import_map = load_import_map("studio/assets/configs/rbx_import_map.json");

struct WaitingProperty {
	std::string targetId;
	Engine::Property* property = nullptr;
	Engine::InstancePtr instance;
};

struct RefQueue {
	std::vector<WaitingProperty> waitingProperties;
	std::vector<std::pair<std::string, Engine::InstancePtr>> idMap;
};

static bool releaseRefQueue(RefQueue& queue) {
	std::unordered_map<std::string, Engine::Instance*> ids;
	for (auto& [id, inst] : queue.idMap) ids[id] = inst.get();

	for (auto& waiting : queue.waitingProperties) {
		if (!waiting.property) continue;

		auto it = ids.find(waiting.targetId);
		if (it == ids.end()) continue;

		waiting.property->setValue(waiting.instance.get(), it->second);
	}
	return true;
}

static bool processProperties(pugi::xml_node instanceNode, Engine::InstancePtr instance, RefQueue& refQueue) {
	for (pugi::xml_node node : instanceNode.children()) {
		if (node.type() != pugi::node_element) {
			continue;
		}

		std::string propertyName = node.attribute("name").as_string();

		Engine::ClassDescriptor* instanceDescriptor = Engine::GetClassDescriptor(std::string(instance->getClassName()));
		if (!instanceDescriptor) continue;

		Engine::Property* property = instanceDescriptor->getProperty(propertyName);
		if (!property) continue;

		std::string propertyType = node.name();
		std::string propertyValue = node.text().as_string();

		if (propertyName == "Name") {
			property->setValue(instance.get(), std::string_view(propertyValue));
		}

		if (propertyType == "Ref") {
			refQueue.waitingProperties.emplace_back(propertyValue, property, instance);
		}
	}

	return true;
}

static bool processChildren(pugi::xml_node rootNode, Engine::InstancePtr parent, RefQueue& refQueue) {
	for (pugi::xml_node node : rootNode.children()) {
		if (node.type() != pugi::node_element) {
			continue;
		}

		if (std::string_view(node.name()) == "Scenes") {
			for (pugi::xml_node sceneNode : node.children()) {
				if (sceneNode.type() != pugi::node_element) {
					continue;
				}

				if (parent->getClassName() == "DataModel") {
					processChildren(sceneNode, parent, refQueue);
					continue;
				}
			}
		}

		pugi::xml_attribute className = node.attribute("class");
		std::string itemId = node.attribute("id").as_string();

		if (className) {
			Engine::InstancePtr newInstance = Engine::CreateInstance(className.value());
			if (newInstance) {
				pugi::xml_node propertiesNode = node.child("Properties");
				processProperties(propertiesNode, newInstance, refQueue);
				newInstance->setLockedParent(parent.get());

				processChildren(node, newInstance, refQueue);
				refQueue.idMap.emplace_back(itemId.empty() ? "0" : itemId, newInstance);

				auto* dataModel = dynamic_cast<Engine::DataModel*>(parent.get());
				if (!dataModel) continue;

				dataModel->getEngine()->getProvider()->create(newInstance.get());
			}
		}

	}

	return true;
}

static bool processRbxlx(pugi::xml_node rootNode, Engine::InstancePtr parent, pugi::xml_node templateRoot) {
	for (pugi::xml_node node : rootNode.children()) {
		if (node.type() != pugi::node_element) {
			continue;
		}

		pugi::xml_attribute defaultClassName = node.attribute("class");

		if (defaultClassName) {
			json::json_pointer ptr("/classes");
			ptr.push_back(defaultClassName.value());

			std::string targetClass = defaultClassName.value();
			if (rbx_import_map.contains(ptr)) {
				targetClass = rbx_import_map[ptr].get<std::string>();
			}

			Engine::ClassDescriptor* desc = Engine::GetClassDescriptor(targetClass);
			if (!desc) continue;

			pugi::xml_node itemProperties = node.child("Properties");
			
			Engine::InstancePtr newInstance = Engine::CreateInstance(defaultClassName.value());
			if (newInstance) {
				for (pugi::xml_node property : itemProperties.children()) {
					if (node.type() != pugi::node_element) {
						continue;
					}

					pugi::xml_attribute propertyName = property.attribute("name");
					std::cout << propertyName.value() << std::endl;

				}

				for (const Engine::Property* prop : desc->getAllProperties()) {

				}

				newInstance->setLockedParent(parent.get());

				//processChildren(node, newInstance);
			}
		}
	}

	return true;
}

namespace Engine {

	bool PlaceDeserializer::loadFromFile(std::string_view placeData, Engine::EngineInstance* engine) {
		pugi::xml_document document;
		pugi::xml_parse_result result = document.load_string(placeData.data());

		if (!result) return false;

		pugi::xml_node root = document.child("game");

		for (std::string serviceName : Engine::defaultServices) {
			Engine::InstancePtr serviceInstance = Engine::CreateInstance(serviceName);
			if (serviceInstance) {
				serviceInstance->setLockedParent(engine->getDataModel().get());
				engine->getProvider()->create(serviceInstance.get());
			}
		}

		RefQueue refQueue;
		bool processed = processChildren(root, engine->getDataModel()->shared_from_this(), refQueue);
		releaseRefQueue(refQueue);
		
		return processed;
	}

	bool PlaceDeserializer::loadFromRoblox(std::string_view placeData, std::string_view templateData, Engine::DataModel* dataModel) {
		pugi::xml_document robloxDocument;
		pugi::xml_parse_result robloxResult = robloxDocument.load_string(placeData.data());

		pugi::xml_document defaultTemplateDocument;
		pugi::xml_parse_result defaultTemplateResult = defaultTemplateDocument.load_string(templateData.data());

		if (!robloxDocument || !defaultTemplateDocument) return false;

		pugi::xml_node templateRoot = defaultTemplateDocument.child("game");
		pugi::xml_node root = robloxDocument.child("roblox");

		return processRbxlx(root, dataModel->shared_from_this(), templateRoot);
	}

	bool PlaceDeserializer::loadScene(std::string_view sceneName, std::string_view filePath, Engine::InstancePtr dataModel) {
		const std::string pathStr(filePath);

		pugi::xml_document document;
		const pugi::xml_parse_result result = document.load_file(pathStr.c_str());
		if (!result) return false;

		pugi::xml_node root = document.child("game");
		pugi::xml_node sceneIndex = document.child("sceneIndex");

		std::string_view sceneId = "0";
		for (pugi::xml_node sceneNode : sceneIndex.children()) {
			if (sceneNode.type() != pugi::node_element) {
				continue;
			}

			std::string_view nodeName = sceneNode.name();
			if (nodeName != sceneName) continue;

			std::string_view nodeId = sceneNode.attribute("id").value();
			if (nodeId.length() == 0) continue;

			sceneId = nodeId;
		}

		for (pugi::xml_node node : root.children()) {
			if (node.type() != pugi::node_element) {
				continue;
			}

			if (std::string_view(node.name()) == "Scenes") {
				for (pugi::xml_node sceneNode : node.children()) {
					if (sceneNode.type() != pugi::node_element) {
						continue;
					}

					const std::string_view nodeId = sceneNode.attribute("id").value();
					if (nodeId == sceneId) continue;

					//processChildren(sceneNode, dataModel);
					continue;
				}
			}
		}

		return true;
	}
}