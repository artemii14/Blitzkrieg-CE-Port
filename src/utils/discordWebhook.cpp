#include "discordWebhook.hpp"

#include <Geode/utils/string.hpp>
#include <array>
#include <cctype>

std::string trimDiscordWebhook(std::string_view url)
{
  std::size_t first = 0;
  while (first < url.size() && std::isspace(static_cast<unsigned char>(url[first])))
    ++first;

  std::size_t last = url.size();
  while (last > first && std::isspace(static_cast<unsigned char>(url[last - 1])))
    --last;

  return std::string(url.substr(first, last - first));
}

bool isValidDiscordWebhookUrl(std::string_view url)
{
  constexpr std::string_view scheme = "https://";
  if (url.size() <= scheme.size() || url.substr(0, scheme.size()) != scheme)
    return false;

  auto rest = url.substr(scheme.size());
  auto hostEnd = rest.find('/');
  if (hostEnd == std::string_view::npos || hostEnd == 0)
    return false;

  std::string host = geode::utils::string::toLower(std::string(rest.substr(0, hostEnd)));
  static constexpr std::array<std::string_view, 4> allowedHosts = {
      "discord.com",
      "canary.discord.com",
      "ptb.discord.com",
      "discordapp.com",
  };

  bool hostAllowed = false;
  for (auto allowed : allowedHosts)
  {
    if (host == allowed)
    {
      hostAllowed = true;
      break;
    }
  }
  if (!hostAllowed)
    return false;

  auto path = rest.substr(hostEnd);
  constexpr std::string_view prefix = "/api/webhooks/";
  if (!path.starts_with(prefix))
    return false;

  // Require /api/webhooks/<id>/<token> with non-empty id and token.
  auto idAndToken = path.substr(prefix.size());
  auto slash = idAndToken.find('/');
  if (slash == std::string_view::npos || slash == 0 || slash + 1 >= idAndToken.size())
    return false;

  // Reject embedded credentials/fragments that could confuse URL parsing.
  return host.find_first_of("@?#") == std::string::npos;
}
