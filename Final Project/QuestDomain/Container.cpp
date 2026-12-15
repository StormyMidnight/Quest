#include "Container.hpp"

std::string Container::use(Character&)
{
	open_ = !open_;
	return open_ ? "You open the " + name_ + "." : "You close the " + name_ + ".";
}

std::string Container::describe() const
{
	std::string s = description_;

	if (!open_) { return s + " It is closed."; }
	if (contents_.empty()) { return s + " It is empty."; }

	s += " It contains:";

	for (const auto& i : contents_)
	{
		s += "\n  - " + i->name();
	}

	return s;
}

std::unique_ptr<Item> Container::take(const std::string& id)
{
	if (!open_) { return nullptr; }

	if (id == "") { return nullptr; }

	for (auto it = contents_.begin(); it != contents_.end(); ++it)
	{
		if ((*it)->id() == id)
		{
			auto out = std::move(*it);
			contents_.erase(it);
			return out;
		}
	}
	return nullptr;
}

void Container::put(std::unique_ptr<Item> item)
{
	contents_.push_back(std::move(item));
}