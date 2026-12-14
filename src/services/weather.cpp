#include "services/weather.hpp"
#include "core/config.hpp"
#include <windows.h>
#include <winhttp.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <map>
#include <format>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <chrono>

namespace ni::weather {
using namespace winrt::Windows::Data::Json;
using Clock=std::chrono::system_clock;
using namespace std::chrono_literals;
namespace {
struct Request {
  HINTERNET handle;
  ~Request(){if(handle)WinHttpCloseHandle(handle);}
};
constexpr std::array points{L"41.01&lon=28.98",L"39.93&lon=32.86",L"38.42&lon=27.14",
                            L"51.51&lon=-0.13",L"52.52&lon=13.40",L"40.71&lon=-74.01"};
std::string fetch(size_t city,Clock::time_point& expiry,std::stop_token stop){
  Request session{WinHttpOpen(L"NativeIsland/0.8.12 github.com/ajaroste/NativeIsland",
      WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,0)};
  if(!session.handle||!WinHttpSetTimeouts(session.handle,3000,3000,4000,4000))return {};
  Request host{WinHttpConnect(session.handle,L"api.met.no",443,0)};
  if(!host.handle)return {};
  auto uri=std::wstring(L"/weatherapi/locationforecast/2.0/complete?lat=")+points.at(city);
  Request req{WinHttpOpenRequest(host.handle,L"GET",uri.c_str(),nullptr,nullptr,nullptr,WINHTTP_FLAG_SECURE)};
  DWORD redirect=WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
  if(!req.handle||stop.stop_requested()||
     !WinHttpSetOption(req.handle,WINHTTP_OPTION_REDIRECT_POLICY,&redirect,sizeof(redirect))||
     !WinHttpSendRequest(req.handle,nullptr,0,nullptr,0,0,0)||!WinHttpReceiveResponse(req.handle,nullptr))return {};
  DWORD status{},length=sizeof(status);
  if(!WinHttpQueryHeaders(req.handle,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,
      nullptr,&status,&length,nullptr)||status!=200)return {};
  SYSTEMTIME expires{};
  length=sizeof(expires);
  FILETIME ft{};
  if(WinHttpQueryHeaders(req.handle,WINHTTP_QUERY_EXPIRES|WINHTTP_QUERY_FLAG_SYSTEMTIME,
       nullptr,&expires,&length,nullptr)&&SystemTimeToFileTime(&expires,&ft)){
    ULARGE_INTEGER ticks{};
    ticks.HighPart=ft.dwHighDateTime;ticks.LowPart=ft.dwLowDateTime;
    auto seconds=static_cast<long long>(ticks.QuadPart/10000000)-11644473600LL;
    if(seconds>0&&seconds<4102444800LL)expiry=std::max(expiry,Clock::from_time_t(seconds));
  }
  std::string bytes;
  char chunk[8192];
  auto deadline=std::chrono::steady_clock::now()+10s;
  while(!stop.stop_requested()&&std::chrono::steady_clock::now()<deadline&&bytes.size()<1048576){
    DWORD got{};
    if(!WinHttpReadData(req.handle,chunk,sizeof(chunk),&got))return {};
    if(!got)return bytes;
    bytes.append(chunk,got);
  }
  return {};
}
}

std::wstring forecast(const std::string& json,bool tr){
  auto series=JsonObject::Parse(winrt::to_hstring(json)).GetNamedObject(L"properties").GetNamedArray(L"timeseries");
  if(!series.Size()||series.Size()>512)throw std::runtime_error("weather data");
  std::map<std::wstring,std::pair<double,double>> days;
  std::wstring summary,hours;
  for(auto item:series){
    auto point=item.GetObject();
    std::wstring time(point.GetNamedString(L"time"));
    if(time.size()!=20||time.back()!=L'Z'||time[10]!=L'T')throw std::runtime_error("weather time");
    auto data=point.GetNamedObject(L"data");
    auto details=data.GetNamedObject(L"instant").GetNamedObject(L"details");
    double temp=details.GetNamedNumber(L"air_temperature");
    if(!std::isfinite(temp)||temp< -100||temp>70)throw std::runtime_error("temperature");
    auto& range=days.try_emplace(time.substr(0,10),temp,temp).first->second;
    range.first=std::min(range.first,temp);range.second=std::max(range.second,temp);
    if(summary.empty()){
      auto wind=details.GetNamedNumber(L"wind_speed",-1);
      auto humidity=details.GetNamedNumber(L"relative_humidity",-1);
      summary=std::format(L"{}  {:.1f} °C",time,temp);
      if(wind>=0&&wind<150&&humidity>=0&&humidity<=100){
        double pressure=humidity/100*6.105*std::exp(17.27*temp/(237.7+temp));
        summary+=std::format(L"   {} {:.1f} °C",tr?L"Hissedilen ≈":L"Feels like ≈",temp+.33*pressure-.70*wind-4);
      }
    }
    if(hours.size()<600 && data.HasKey(L"next_1_hours")){
      auto next=data.GetNamedObject(L"next_1_hours").GetNamedObject(L"details");
      auto chance=next.GetNamedNumber(L"probability_of_precipitation",-1);
      hours+=std::format(L"{}  {:.1f} °C   ",time.substr(5,11),temp);
      if(chance>=0&&chance<=100)hours+=std::format(L"{} {:.0f}%",tr?L"Yağış":L"Precipitation",chance);
      hours+=L"\n";
    }
  }
  summary+=tr?L"\n\nGünlük aralık (UTC)\n":L"\n\nDaily range (UTC)\n";
  int count=0;
  for(auto& [day,range]:days){
    if(count++>=7)break;
    summary+=std::format(L"{}   {:.1f} … {:.1f} °C\n",day,range.first,range.second);
  }
  return summary+(tr?L"\nSaatlik (UTC)\n":L"\nHourly (UTC)\n")+hours+
    L"\nMET Norway · Locationforecast · CC BY 4.0\nhttps://creativecommons.org/licenses/by/4.0/\n"+
    (tr?L"Aralıklar ve hissedilen sıcaklık yerel hesaplanır.":L"Ranges and apparent temperature calculated locally.");
}

std::wstring load(size_t city,bool tr,std::stop_token stop){
  return cached_forecast(Config::path().parent_path()/L"weather",city,tr,stop,fetch);
}

std::wstring cached_forecast(const std::filesystem::path& dir,size_t city,bool tr,
                             std::stop_token stop,const Fetch& provider){
  if(city>=cities.size()||stop.stop_requested())return {};
  std::filesystem::create_directories(dir);
  auto path=dir/(std::to_wstring(city)+L".cache");
  auto now=Clock::now();
  std::wstring old;
  std::error_code ec;
  if(std::filesystem::file_size(path,ec)<1048640&&!ec){
    try{
      std::ifstream in(path,std::ios::binary);
      long long expiry{};
      if(in>>expiry){
        std::string bytes{std::istreambuf_iterator<char>(in),{}};
        old=forecast(bytes,tr);
        if(expiry>Clock::to_time_t(now))return old;
      }
    }catch(...){}
  }
  auto expiry=now+1h;
  try{
    auto bytes=provider(city,expiry,stop);
    if(stop.stop_requested())return {};
    if(!bytes.empty()){
      auto result=forecast(bytes,tr);
      auto tmp=path;tmp+=L".tmp";
      std::ofstream out(tmp,std::ios::binary|std::ios::trunc);
      out<<Clock::to_time_t(expiry)<<'\n'<<bytes;
      out.close();
      if(out)MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
      return result;
    }
  }catch(...){}
  if(old.empty())return tr?L"Tahmin alınamadı.":L"Forecast unavailable.";
  return (tr?L"Çevrimdışı · Eski tahmin\n":L"Offline · Stale forecast\n")+old;
}
}
