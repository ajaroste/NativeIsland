#pragma once
#include "services/clipboard_entry.hpp"
#include <shlwapi.h>
#include <filesystem>
#include <span>

namespace ni {
// Encode before CREATE_NEW so codec errors leave the destination untouched.
inline bool export_png(const std::filesystem::path& path,UINT w,UINT h,
                       std::span<const unsigned char> bgra){
  if(!w||!h||w>16384||h>16384||w*h>16777216||bgra.size()!=size_t(w)*h*4)return false;
  ComPtr<IWICImagingFactory> factory;
  ComPtr<IWICBitmapEncoder> encoder;
  ComPtr<IWICBitmapFrameEncode> frame;
  ComPtr<IStream> output;
  if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
      __uuidof(IWICImagingFactory),reinterpret_cast<void**>(factory.put())))||
     FAILED(factory->CreateEncoder(GUID_ContainerFormatPng,nullptr,encoder.put()))||
     FAILED(CreateStreamOnHGlobal(nullptr,TRUE,output.put())))return false;
  auto format=GUID_WICPixelFormat32bppBGRA;
  bool encoded=SUCCEEDED(encoder->Initialize(output.get(),WICBitmapEncoderNoCache))&&
         SUCCEEDED(encoder->CreateNewFrame(frame.put(),nullptr))&&SUCCEEDED(frame->Initialize(nullptr))&&
         SUCCEEDED(frame->SetSize(w,h))&&SUCCEEDED(frame->SetPixelFormat(&format))&&
         IsEqualGUID(format,GUID_WICPixelFormat32bppBGRA)&&
         SUCCEEDED(frame->WritePixels(h,w*4,static_cast<UINT>(bgra.size()),const_cast<BYTE*>(bgra.data())))&&
         SUCCEEDED(frame->Commit())&&SUCCEEDED(encoder->Commit())&&SUCCEEDED(output->Commit(STGC_DEFAULT));
  if(!encoded)return false;
  STATSTG stats{};
  HGLOBAL data{};
  if(FAILED(output->Stat(&stats,STATFLAG_NONAME))||stats.cbSize.HighPart||
     FAILED(GetHGlobalFromStream(output.get(),&data)))return false;
  auto bytes=GlobalLock(data);
  if(!bytes)return false;
  auto file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
  bool saved=false;
  if(file!=INVALID_HANDLE_VALUE){
    DWORD written{};
    saved=WriteFile(file,bytes,stats.cbSize.LowPart,&written,nullptr)&&written==stats.cbSize.LowPart;
    CloseHandle(file);
  }
  GlobalUnlock(data);
  return saved;
}
}
