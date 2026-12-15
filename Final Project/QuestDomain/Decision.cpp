#include "Decision.hpp"

std::string toString(Decision d) {
	switch (d) {
	case Decision::Yes: return "yes";
	case Decision::No: return "no";
	}
	return "?";
}