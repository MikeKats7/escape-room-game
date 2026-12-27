#pragma once
#include <string>
#include <vector>

struct Item
{
	std::string name;
	std::string texture;
	float width;
	float height;
};


class Inventory
{
	std::vector<Item> m_items;

public:
	void add(const std::string& name, const std::string& texture, float img_w, float img_h);
	bool has(const std::string& name) const;
	void remove(const std::string name);
	void draw() const;
};
