#pragma once

#include "Item.hpp"

const int CONTAINER_WEIGHT = 2;

class Container : public Item {
public:
	Container(
		std::string id, 
		std::string name, 
		std::string desc, 
		bool takeable = false)
		: Item(
			std::move(id), 
			std::move(name), 
			std::move(desc), 
			CONTAINER_WEIGHT,
			takeable) {
	}

	/// <summary>
	/// Using a container opens or closes it.
	/// </summary>
	std::string use(Character& user) override;

	/// <summary>
	/// Returns if container is open or not.
	/// If open, returns its contents if any.
	/// </summary>
	std::string describe() const override;

	/// <summary>
	/// Retrieve an item from the container.
	/// </summary>
	std::unique_ptr<Item> take(const std::string& id);

	/// <summary>
	/// Transfers an item to the container.
	/// </summary>
	void put(std::unique_ptr<Item> item);

	/// <summary>
	/// A flag indicating whether the container is open or not.
	/// An open container exposes its contents to the scene.
	/// </summary>
	bool isOpen() const { return open_; }

	bool isEmpty() const { return contents_.empty(); }

	/// <summary>
	/// Read-only view of contents regardless of open state (used by the Oracle).
	/// </summary>
	const std::vector<std::unique_ptr<Item>>& contents() const { return contents_; }
private:
	bool open_ = false;
	std::vector<std::unique_ptr<Item>> contents_;
};
