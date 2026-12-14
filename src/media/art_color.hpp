#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>

namespace ni {
// WIC premultiplied BGRA. Ignore nearly transparent pixels and weight
// saturated colors more heavily than gray borders.
inline std::uint32_t art_color(std::span<const std::uint8_t> pixels){
  std::uint64_t weight=0,red=0,green=0,blue=0;
  for(size_t i=0;i+3<pixels.size();i+=4){
    if(pixels[i+3]<240)continue;
    unsigned b=pixels[i],g=pixels[i+1],r=pixels[i+2];
    unsigned w=std::max({r,g,b})-std::min({r,g,b});
    red+=r*w;green+=g*w;blue+=b*w;weight+=w;
  }
  if(!weight)return 0;
  return static_cast<std::uint32_t>(((red/weight)<<16)|((green/weight)<<8)|(blue/weight));
}
}
