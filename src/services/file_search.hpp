#pragma once
#include <optional>
#include <stop_token>
#include <string>
#include <vector>

namespace ni {
// Windows Search only. A missing result means the provider was unavailable.
std::optional<std::vector<std::wstring>> search_files(const std::wstring&,std::stop_token);
}
