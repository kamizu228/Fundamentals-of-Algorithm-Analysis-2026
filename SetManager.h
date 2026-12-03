#pragma once

#include "KDTree.h"
#include <string>
#include <unordered_map>
#include <vector>

// Зберігає незалежні іменовані множини, які реалізовані як KD-дерева.
class SetManager {
public:
	bool createSet(const std::string& name);
	bool insertPoint(const std::string& name, const Point& point);
	bool hasSet(const std::string& name);
	bool containsPoint(const std::string& name, const Point& point);
	bool printTree(const std::string& name);
	bool searchTree(const Command& command, std::vector<Point>& result);

private:
	std::unordered_map<std::string, KDTree> sets;
};
