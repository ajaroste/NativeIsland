#pragma once
#include "files/image_export.hpp"
#include <commdlg.h>
#include <thread>

namespace ni {
class Screenshot {
  bool success_{};
  std::jthread writer_;
  static ClipboardEntry capture(RECT area){
    ClipboardEntry result;
    const LONG w=area.right-area.left,h=area.bottom-area.top;
    if(w<=0||h<=0||w>16384||h>16384||w*h>16777216)return {};
    BITMAPINFO info{};
    auto& header=info.bmiHeader;
    header.biSize=sizeof(header);header.biWidth=w;header.biHeight=-h;
    header.biPlanes=1;header.biBitCount=32;
    result.pixels.resize(size_t(w)*h*4);
    HDC screen=GetDC(nullptr);
    if(!screen)return {};
    HDC memory=CreateCompatibleDC(screen);
    void* bits=nullptr;
    HBITMAP bitmap=CreateDIBSection(screen,&info,DIB_RGB_COLORS,&bits,nullptr,0);
    if(memory&&bitmap&&bits){
      auto original=SelectObject(memory,bitmap);
      if(original&&BitBlt(memory,0,0,w,h,screen,area.left,area.top,SRCCOPY)&&GdiFlush()){
        memcpy(result.pixels.data(),bits,result.pixels.size());
        result.width=w;result.height=h;
      }
      if(original)SelectObject(memory,original);
    }
    if(bitmap)DeleteObject(bitmap);
    if(memory)DeleteDC(memory);
    ReleaseDC(nullptr,screen);
    if(!result.width)return {};
    for(size_t i=3;i<result.pixels.size();i+=4)result.pixels[i]=255;
    result.dib.resize(sizeof(header)+result.pixels.size());
    memcpy(result.dib.data(),&header,sizeof(header));
    memcpy(result.dib.data()+sizeof(header),result.pixels.data(),result.pixels.size());
    return result;
  }
public:
  static constexpr UINT ready=WM_APP+34;
  void finish(HWND owner){
    if(!writer_.joinable())return;
    writer_.join();
    if(!success_)MessageBoxW(owner,L"PNG yazılamadı. Yeni bir dosya adı seçin.",L"NativeIsland",MB_ICONWARNING);
  }
  void take(HWND owner,bool active){
    if(writer_.joinable())return;
    RECT screen{GetSystemMetrics(SM_XVIRTUALSCREEN),GetSystemMetrics(SM_YVIRTUALSCREEN)};
    screen.right=screen.left+GetSystemMetrics(SM_CXVIRTUALSCREEN);
    screen.bottom=screen.top+GetSystemMetrics(SM_CYVIRTUALSCREEN);
    RECT area=screen;
    if(active){
      auto window=GetForegroundWindow();
      RECT bounds{};
      if(!window||window==owner||IsIconic(window)||!GetWindowRect(window,&bounds)||
         !IntersectRect(&area,&screen,&bounds)){MessageBeep(MB_ICONWARNING);return;}
    }
    try{
      auto shot=capture(area);
      if(!shot.image()){MessageBeep(MB_ICONWARNING);return;}
      if(!copy_clipboard(owner,shot))MessageBoxW(owner,L"Görüntü panoya kopyalanamadı.",L"NativeIsland",MB_ICONWARNING);
      shot.dib={};
      show_clipboard_preview(GetModuleHandleW(nullptr),owner,shot,L"Ekran görüntüsü");
      if(MessageBoxW(owner,L"Yeni bir PNG dosyasına kaydedilsin mi?",L"NativeIsland",MB_YESNO|MB_DEFBUTTON2)!=IDYES)return;
      wchar_t filename[32768]{};
      OPENFILENAMEW dialog{sizeof(dialog)};
      dialog.hwndOwner=owner;dialog.lpstrFile=filename;dialog.nMaxFile=32768;
      dialog.lpstrFilter=L"PNG\0*.png\0";dialog.lpstrDefExt=L"png";
      dialog.Flags=OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
      if(!GetSaveFileNameW(&dialog))return;
      writer_=std::jthread([this,owner,path=std::filesystem::path(filename),shot=std::move(shot)]{
        success_=false;
        auto hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(SUCCEEDED(hr)){
          try{success_=export_png(path,shot.width,shot.height,shot.pixels);}catch(...){}
          CoUninitialize();
        }
        PostMessageW(owner,ready,0,0);
      });
    }catch(...){MessageBeep(MB_ICONWARNING);}
  }
};
}
