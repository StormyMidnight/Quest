#include "OraclesLib.hpp"

namespace GameObjectsLib {
	std::unique_ptr<Oracle> createOracle(const Level& level) {
		return std::make_unique<Oracle>(ORACLE_ID, ORACLE_NAME, "A hooded figure wreathed in drifting mist, with eyes like twin pale moons. It knows everything. Try 'talk oracle'.", level);
	}
}
