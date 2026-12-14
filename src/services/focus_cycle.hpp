#pragma once
#include <array>
#include <chrono>

namespace ni {
class FocusCycle {
  static constexpr std::array<int,8> minutes{25,5,25,5,25,5,25,15};
  size_t phase_=minutes.size();
public:
  void start(){phase_=0;}
  void stop(){phase_=minutes.size();}
  bool active()const{return phase_<minutes.size();}
  bool rest()const{return active()&&phase_%2==1;}
  size_t round()const{return active()?phase_/2+1:0;}
  std::chrono::minutes duration()const{return std::chrono::minutes(active()?minutes[phase_]:0);}
  bool next(){if(active())++phase_;return active();}
};
}
