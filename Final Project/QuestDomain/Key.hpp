#pragma once

#include "Item.hpp"
#include "Container.hpp"

class Container;

class Key : public Item {
public:
	Key(
		std::string id,
		std::string name,
		std::string desc)
		: Item(
			std::move(id),
			std::move(name),
			std::move(desc),
			0) {}
};