#include "Action.hpp"

std::string toString(ActionVerb actVerb) {
	switch (actVerb) {
	case ActionVerb::Go:  return "go";
	case ActionVerb::Take:  return "take";
	case ActionVerb::Drop:  return "drop";
	case ActionVerb::Inspect:  return "inspect";
	case ActionVerb::Search:  return "search";
	case ActionVerb::Use:  return "use";
	case ActionVerb::Open:  return "open";
	case ActionVerb::Close:  return "close";
	case ActionVerb::Talk:  return "talk";
	case ActionVerb::Attack:  return "attack";
	case ActionVerb::Flee:  return "flee";
	}
	return "?";
}