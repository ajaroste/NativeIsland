#pragma once
#include "files/image_export.hpp"
#include "files/preview.hpp"
#include <stop_token>
#include <vector>

namespace ni {
// Only opaque raster inputs. Reuse the same WIC size and format checks
// as file preview. Each output is independent and created exclusively.
template<class Progress>
size_t png_batch(const std::vector<std::filesystem::path>& files,std::stop_token stop,Progress progress){
  size_t saved=0,index=0;
  for(const auto& path:files){
    if(stop.stop_requested())break;
    try{
      auto ext=path.extension().wstring();
      if(!ext.empty())CharLowerBuffW(ext.data(),static_cast<DWORD>(ext.size()));
      if(ext==L".jpg"||ext==L".jpeg"||ext==L".bmp"){
        ClipboardEntry image;
        std::wstring title;
        FilePreview::read(path,image,title);
        if(stop.stop_requested())break;
        auto output=path;output+=L".png";
        if(image.image()&&export_png(output,image.width,image.height,image.pixels))++saved;
      }
    }catch(...){}
    progress(++index,files.size());
  }
  return saved;
}
}
