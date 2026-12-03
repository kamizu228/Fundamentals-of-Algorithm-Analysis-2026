#include "SetManager.h"
#include <iostream>

bool SetManager::createSet(const std::string& name) {
	if (sets.find(name) != sets.end()) {
		return false;
	}

	sets.try_emplace(name);

	return true;
}

bool SetManager::insertPoint(const std::string& name, const Point& point) {
	auto it = sets.find(name);
	if (it == sets.end()) {
		return false;
	}

	return it->second.insert(point);
}

bool SetManager::hasSet(const std::string& name) {
	return sets.find(name) != sets.end();
}

bool SetManager::containsPoint(const std::string& name, const Point& point) {
	auto it = sets.find(name);
	if (it == sets.end()) {
		return false;
	}
	return it->second.search(point);
}

bool SetManager::printTree(const std::string& name) {
	auto it = sets.find(name);
	if (it == sets.end()) {
		return false;
	}

	std::cout << "KDTree:\n";
	it->second.print();
	return true;
}

bool SetManager::searchTree(const Command& command, std::vector<Point>& result) {
	auto it = sets.find(command.set_name);
	if (it == sets.end()) {
		return false;
	}

	switch (command.search_type) {
	case SearchType::ALL:
		it->second.collect(result);
		break;
	case SearchType::INSIDE:
		it->second.searchInside({command.x, command.y}, {command.x2, command.y2}, result);
		break;
	case SearchType::ABOVE_TO:
		it->second.searchAbove(command.y, result);
		break;
	case SearchType::NN:
		it->second.searchNearest({command.x, command.y}, result);
		break;
	}
	return true;
}
