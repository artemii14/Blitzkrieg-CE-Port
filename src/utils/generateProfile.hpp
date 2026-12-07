#pragma once

#include <vector>
#include <string>
#include <Geode/Geode.hpp>
#include "../serialization/profile/index.hpp"
#include "generateStages.hpp"

Profile makeProfile(const std::string &profileName, const std::vector<float> &sps);
matjson::Value generateProfile(const std::string &profileName, const std::vector<float> &sps);
