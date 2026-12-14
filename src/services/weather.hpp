#pragma once
#include <array>
#include <chrono>
#include <functional>
#include <filesystem>
#include <stop_token>
#include <string>
namespace ni::weather {
inline constexpr std::array cities{L"İstanbul",L"Ankara",L"İzmir",L"London",L"Berlin",L"New York"};
std::wstring forecast(const std::string& json,bool tr);
using Fetch=std::function<std::string(size_t,std::chrono::system_clock::time_point&,std::stop_token)>;
std::wstring cached_forecast(const std::filesystem::path& dir,size_t city,bool tr,
                             std::stop_token stop,const Fetch& provider);
std::wstring load(size_t city,bool tr,std::stop_token stop);
}
