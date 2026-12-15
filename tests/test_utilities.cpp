#include "services/focus_cycle.hpp"
#include "services/screen_time.hpp"
#include "core/module.hpp"
#include "media/art_color.hpp"
#include "animation/spring.hpp"
#include "media/lyrics.hpp"
#include "services/launcher_rank.hpp"
#include "ui/theme.hpp"

int main(){
  ni::FocusCycle cycle;
  cycle.start();
  for(int i=0;i<8;++i){
    if(cycle.rest()!=bool(i%2)||cycle.duration().count()!=(i==7?15:i%2?5:25))return 13;
    cycle.next();
  }
  if(cycle.active()||cycle.next())return 14;
  ni::ScreenTime usage;
  usage.record(1,L"expired");usage.record(2,L"app");usage.record(8,L"app");
  auto times=usage.rows(8);
  if(times.size()!=1||times.front().today!=1||times.front().week!=2)return 11;
  usage.clear();
  if(!usage.rows(8).empty())return 12;
  ni::Module module;
  int resources=0;
  module.Initialize([&]{++resources;return true;},[&]{--resources;});
  if(!module.Start()||!module.Start()||resources!=1)return 7;
  module.Suspend();module.Suspend();
  if(resources||!module.Resume()||resources!=1)return 8;
  module.Stop();module.Stop();module.Dispose();
  if(resources||module.Start())return 9;
  module.Initialize([&]()->bool{++resources;throw 1;},[&]{--resources;});
  if(module.Start()||resources||module.running())return 10;
  const std::uint8_t pixels[]{0,0,255,255,0,255,0,0,120,120,120,255};
  if(ni::art_color(pixels)!=0xff0000)return 6;
  ni::Lyrics lyrics(L"\ufeff[00:03.100][00:01.02]İstanbul\r\n[00:60]bad\n[00:02]\n[999999:01]bad");
  if(lyrics.lines.size()!=3||!lyrics.at(1).empty()||lyrics.at(1.02)!=L"İstanbul"||
     !lyrics.at(2).empty()||lyrics.at(3.1)!=L"İstanbul"||lyrics.at(1.5)!=L"İstanbul")return 1;
  if(!ni::Lyrics(std::wstring(262145,L'x')).lines.empty())return 2;
  std::vector<ni::LauncherEntry> entries(2000,{L"App",L"",L"app"});
  entries.back().favorite=true;
  entries[500].used=7;
  entries[501].used=8;
  auto rows=ni::rank_launcher(entries,L"ap");
  if(rows.size()!=100||rows[0]!=1999||rows[1]!=501||rows[2]!=500||
     !ni::rank_launcher(entries,L"absent").empty())return 3;
  ni::Spring width;
  width.reset(170);
  for(int i=0;i<10000;++i){
    int hz[]={60,120,144,165};
    for(float target:{440.f,170.f}){
      width.target(target);
      for(int frame=0;frame<hz[i%4]*2&&!width.settled();++frame)
        width.update(1.f/hz[i%4]);
      if(width.value()!=target)return 4;
    }
  }
  for(int i=0;i<1000;++i)
    if(ni::theme_for(i%6,i).accent!=static_cast<unsigned>(i))return 5;
  return 0;
}
