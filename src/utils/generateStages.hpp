#pragma once

#include <vector>
#include "../serialization/profile/index.hpp"

/// Filters non-finite values, clamps to [0, 100], sorts, removes near-duplicates
/// and guarantees that 0% and 100% are present.
std::vector<float> sanitizeStartposes(std::vector<float> sps);

/// Builds stages directly without a JSON round-trip.
std::vector<Stage> buildStages(std::vector<float> sps);

matjson::Value generateStages(std::vector<float> sps);
