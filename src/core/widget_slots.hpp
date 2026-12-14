#pragma once
#include <array>
#include <algorithm>
namespace ni {
// Stable ids: empty, CPU, GPU, RAM, disk.
struct WidgetSlots {
  std::array<int,4> slots{1,2,3,4};
  void assign(int slot,int id){
    if(slot<0||slot>=4||id<0||id>4)return;
    auto old=std::find(slots.begin(),slots.end(),id);
    if(id&&old!=slots.end())*old=slots[slot];
    slots[slot]=id;
  }
  bool contains(int id)const{return std::find(slots.begin(),slots.end(),id)!=slots.end();}
};
}
