#pragma once
#include <array>
#include <stop_token>
#include <string>
namespace ni::weather {
inline constexpr std::array cities{L"İstanbul",L"Ankara",L"İzmir",L"London",L"Berlin",L"New York"};
std::wstring forecast(const std::string& json,bool tr);
std::wstring load(size_t city,bool tr,std::stop_token stop);
}
