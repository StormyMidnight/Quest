#pragma once

#include "Item.hpp"

class Note : public Item {
public:
	Note(
		std::string id,
		std::string name,
		std::string text)
		: Item(
			std::move(id),
			std::move(name),
			std::move(text),
			0) {}

	/// <summary>
	/// Returns text.
	/// </summary>
	std::string describe() const override;
};