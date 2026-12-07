#pragma once

#include <string>
#include <string_view>

/// Removes leading/trailing ASCII whitespace from a user-entered webhook URL.
std::string trimDiscordWebhook(std::string_view url);

/// Accepts only official Discord HTTPS webhook endpoints, so an imported or
/// mistyped profile cannot silently send run stats to an arbitrary host.
bool isValidDiscordWebhookUrl(std::string_view url);
