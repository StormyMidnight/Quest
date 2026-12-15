#pragma once

#include "Item.hpp"

/// <summary>
/// Light sources illuminate dark rooms, allowing passage through them.
/// </summary>
class LightSource : public Item {
public:
	using Item::Item;

	/// <summary>
	/// Using a light source toggles the lit_ flag.
	/// </summary>
	std::string use(Character& user) override;
	std::string describe() const override;

	/// <summary>
	/// Flag indicating whether light source is lit or not.
	/// </summary>
	bool isLit() const { return lit_; }

private:
	bool lit_ = false;
};