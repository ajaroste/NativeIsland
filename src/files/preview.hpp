#pragma once
#include "services/clipboard_entry.hpp"
#include <filesystem>
#include <fstream>
#include <thread>

namespace ni {
class FilePreview {
  ClipboardEntry entry_;
  std::wstring title_;
  std::jthread worker_;

public:
  static void read(const std::filesystem::path& path,ClipboardEntry& entry_,std::wstring& title_){
    auto attrs=GetFileAttributesW(path.c_str());
    if(attrs==INVALID_FILE_ATTRIBUTES||(attrs&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_OFFLINE|FILE_ATTRIBUTE_REPARSE_POINT)))return;
    auto size=std::filesystem::file_size(path);
    title_=path.filename().wstring()+L" · "+std::to_wstring(size)+L" B";
    auto ext=path.extension().wstring();
    if(ext.empty())return;
    CharLowerBuffW(ext.data(),static_cast<DWORD>(ext.size()));
    if(ext==L".txt"||ext==L".md"||ext==L".log"||ext==L".csv"||ext==L".json"){
      if(size>262144||!size)return;
      std::string data(static_cast<size_t>(size),'\0');
      std::ifstream input(path,std::ios::binary);
      if(!input.read(data.data(),static_cast<std::streamsize>(size))||data.find('\0')!=data.npos)return;
      std::wstring text(data.size(),L'\0');
      int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,data.data(),int(size),text.data(),int(size));
      if(n>0){text.resize(n);entry_.text=std::move(text);}
      return;
    }
    if(size>16*1024*1024||(ext!=L".png"&&ext!=L".jpg"&&ext!=L".jpeg"&&ext!=L".bmp"))return;
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICFormatConverter> converter;
    UINT w{},h{};
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory),reinterpret_cast<void**>(factory.put())))||
       FAILED(factory->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnDemand,decoder.put()))||
       FAILED(decoder->GetFrame(0,frame.put()))||FAILED(frame->GetSize(&w,&h))||
       !w||!h||w>8192||h>8192||w*h>4194304||
       FAILED(factory->CreateFormatConverter(converter.put()))||
       FAILED(converter->Initialize(frame.get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)))return;
    std::vector<unsigned char> pixels(w*h*4);
    if(FAILED(converter->CopyPixels(nullptr,w*4,w*h*4,pixels.data())))return;
    entry_.width=w;entry_.height=h;entry_.pixels=std::move(pixels);
  }
public:
  static constexpr UINT ready=WM_APP+32;
  void open(HWND owner,const std::wstring& path){
    if(worker_.joinable())return;
    entry_={};
    entry_.text=L"Önizleme kullanılamıyor. Dosya boyutu, türü veya erişim izni uygun olmayabilir.";
    title_=L"Dosya önizleme";
    try{
      worker_=std::jthread([this,owner,path]{
        auto hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(SUCCEEDED(hr)){
          try{read(path,entry_,title_);}catch(...){}
          CoUninitialize();
        }
        PostMessageW(owner,ready,0,0);
      });
    }catch(...){MessageBeep(MB_ICONWARNING);}
  }
  void present(HWND owner){
    if(!worker_.joinable())return;
    worker_.join();
    if(IsWindowVisible(owner))show_clipboard_preview(GetModuleHandleW(nullptr),owner,entry_,title_.c_str());
    entry_={};
  }
};
}
