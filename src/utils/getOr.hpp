#pragma once

#include <Geode/Geode.hpp>
#include <utility>

using namespace geode::prelude;

// Additional function for safely parsing value
template <class T>
T getOr(matjson::Value const &value, std::string_view key, T fallback)
{
  return value.get<T>(key).unwrapOr(std::move(fallback));
}
