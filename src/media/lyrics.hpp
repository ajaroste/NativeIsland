#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace ni {
// Adapted from PixelPerch src/music/lyrics.rs (MIT, docs/licenses/PixelPerch.txt).
struct Lyrics {
  struct Line { int ms; std::wstring words; };
  std::vector<Line> lines;

  static int stamp(std::wstring_view s) {
    auto colon=s.find(L':');
    if(colon<1 || colon>3 || s.size()<colon+3)return -1;
    auto digits=[](std::wstring_view part){
      int n=0;
      for(auto c:part){
        if(c<L'0'||c>L'9')return -1;
        n=n*10+int(c-L'0');
      }
      return n;
    };
    int minutes=digits(s.substr(0,colon)), seconds=digits(s.substr(colon+1,2));
    if(minutes<0||seconds<0||seconds>=60)return -1;
    s.remove_prefix(colon+3);
    int ms=(minutes*60+seconds)*1000;
    if(s.empty())return ms;
    if(s.front()!=L'.'||s.size()<2||s.size()>4)return -1;
    int fraction=digits(s.substr(1));
    if(fraction<0)return -1;
    return ms+fraction*(s.size()==2?100:s.size()==3?10:1);
  }

  explicit Lyrics(std::wstring_view input) {
    if(input.size()>262144)return;
    if(input.starts_with(L'\ufeff'))input.remove_prefix(1);
    while(!input.empty() && lines.size()<4096){
      auto end=input.find(L'\n');
      auto line=input.substr(0,end);
      input.remove_prefix(end==input.npos?input.size():end+1);
      if(line.size()>512)continue;
      if(line.ends_with(L'\r'))line.remove_suffix(1);
      auto first=lines.size();
      while(line.starts_with(L'[')&&lines.size()<4096){
        auto close=line.find(L']');
        if(close==line.npos)break;
        int ms=stamp(line.substr(1,close-1));
        if(ms<0)break;
        lines.push_back({ms,{}});
        line.remove_prefix(close+1);
      }
      for(auto i=first;i<lines.size();++i)lines[i].words=line;
    }
    std::stable_sort(lines.begin(),lines.end(),[](auto& a,auto& b){return a.ms<b.ms;});
  }

  std::wstring_view at(double seconds)const{
    auto i=std::upper_bound(lines.begin(),lines.end(),seconds*1000,
      [](double time,const Line& line){return time<line.ms;});
    if(i==lines.begin())return {};
    return (--i)->words;
  }
};
}
