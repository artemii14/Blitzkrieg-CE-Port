#include "generateStages.hpp"
#include <Geode/Geode.hpp>
#include <unordered_set>
#include <algorithm>
#include <cmath>
#include <string>

using namespace geode::prelude;

std::vector<float> sanitizeStartposes(std::vector<float> sps)
{
  constexpr float eps = 0.01f;

  std::vector<float> clean;
  clean.reserve(sps.size() + 2);
  for (float v : sps)
  {
    if (!std::isfinite(v))
      continue;
    clean.push_back(std::clamp(v, 0.f, 100.f));
  }

  clean.push_back(0.f);
  clean.push_back(100.f);
  std::sort(clean.begin(), clean.end());

  std::vector<float> unique;
  unique.reserve(clean.size());
  for (float v : clean)
  {
    if (unique.empty() || v - unique.back() > eps)
      unique.push_back(v);
  }

  if (unique.back() < 100.f - eps)
    unique.push_back(100.f);
  else
    unique.back() = 100.f;

  unique.front() = 0.f;
  return unique;
}

std::vector<Stage> buildStages(std::vector<float> sps)
{
  sps = sanitizeStartposes(std::move(sps));

  std::vector<Stage> stages;

  // To prevent duplicate ranges
  std::unordered_set<std::string> seen;

  for (size_t i = 0; i < sps.size(); ++i)
  {
    std::vector<Range> stageRanges;

    float from1 = sps[sps.size() - 1 - i];
    float to1 = 100.f;
    std::string key1 = std::to_string(from1) + "-" + std::to_string(to1);

    if (from1 < to1 && !seen.count(key1))
    {
      seen.insert(key1);
      stageRanges.push_back(Range{
          .id = geode::utils::random::generateUUID(),
          .from = from1,
          .to = to1,
          .checked = false,
          .consider = true,
          .attempts = 0,
          .note = "",
          .completedAt = 0,
          .completionCounter = 0});
    }

    for (int j = static_cast<int>(sps.size() - i - 1); j > 0; --j)
    {
      float from2 = sps[j - 1];
      float to2 = sps[j + i];
      std::string key2 = std::to_string(from2) + "-" + std::to_string(to2);

      if (from2 < to2 && !seen.count(key2))
      {
        seen.insert(key2);
        stageRanges.push_back(Range{
            .id = geode::utils::random::generateUUID(),
            .from = from2,
            .to = to2,
            .checked = false,
            .note = "",
            .completedAt = 0,
            .completionCounter = 0});
      }
    }

    if (!stageRanges.empty())
    {
      std::sort(stageRanges.begin(), stageRanges.end(),
                [](const Range &a, const Range &b)
                { return a.from < b.from; });

      stages.push_back(Stage{
          .id = geode::utils::random::generateUUID(),
          .stage = static_cast<int>(i + 1),
          .checked = false,
          .note = "",
          .completionCounter = 0,
          .ranges = std::move(stageRanges)});
    }
  }

  return stages;
}

matjson::Value generateStages(std::vector<float> sps)
{
  return matjson::Serialize<std::vector<Stage>>::toJson(buildStages(std::move(sps)));
}
