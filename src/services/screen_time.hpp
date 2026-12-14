#pragma once
#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace ni {
// Only aggregate foreground seconds. No window titles, paths or raw timeline.
class ScreenTime {
  using Totals=std::map<std::wstring,unsigned>;
  std::map<int64_t,Totals> days_;
public:
  void clear(){days_.clear();}
  void record(int64_t day,const std::wstring& name){
    if(name.empty()||name.size()>260)return;
    std::erase_if(days_,[=](auto& entry){return entry.first<day-6||entry.first>day;});
    auto& totals=days_[day];
    if(totals.size()<256||totals.contains(name))++totals[name];
  }
  struct Row{std::wstring app;unsigned today{},week{};};
  std::vector<Row> rows(int64_t day)const{
    Totals sums;
    for(auto& [key,apps]:days_)if(key<=day&&key>=day-6)
      for(auto& [app,time]:apps)sums[app]+=time;
    std::vector<Row> result;
    auto today=days_.find(day);
    for(auto& [name,total]:sums){
      unsigned current=0;
      if(today!=days_.end()&&today->second.contains(name))current=today->second.at(name);
      result.push_back({name,current,total});
    }
    std::sort(result.begin(),result.end(),[](const Row& a,const Row& b){return a.week>b.week;});
    return result;
  }
};
}
