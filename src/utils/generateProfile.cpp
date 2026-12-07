#include "generateProfile.hpp"
#include <cmath>

Profile makeProfile(const std::string &profileName, const std::vector<float> &sps)
{
  Profile profile;

  profile.id = geode::utils::random::generateUUID();
  profile.profileName = profileName;
  profile.discordWebhookForRunNotifications = "";
  profile.discordWebhookForRunNotificationsEnabled = false;

  auto clean = sanitizeStartposes(sps);
  profile.data.tags.clear();
  for (float v : clean)
  {
    if (std::isfinite(v))
      profile.data.tags.push_back(static_cast<int>(v));
  }

  profile.data.stages = buildStages(clean);
  return profile;
}

matjson::Value generateProfile(const std::string &profileName, const std::vector<float> &sps)
{
  return matjson::Serialize<Profile>::toJson(makeProfile(profileName, sps));
}
