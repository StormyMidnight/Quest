#pragma once

#include <memory>
#include "Oracle.hpp"

class Level;

namespace GameObjectsLib {
	const std::string ORACLE_ID   = "oracle";
	const std::string ORACLE_NAME = "Oracle";

	std::unique_ptr<Oracle> createOracle(const Level& level);
}
