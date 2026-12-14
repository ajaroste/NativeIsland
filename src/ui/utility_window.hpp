#pragma once
#include "core/config.hpp"
#include "services/utility_math.hpp"
#include <windows.h>
#include <shellapi.h>
#include <wrl/client.h>
#include "services/launcher_rank.hpp"
#include <shlobj.h>
#include <algorithm>
#include <chrono>
#include <cwctype>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <thread>
#include <vector>

namespace ni {
class UtilityWindow {
public:
  ~UtilityWindow(){close();}
  bool visible()const{return hwnd_&&IsWindowVisible(hwnd_);}
  void close(){if(indexer_.joinable()){indexer_.request_stop();indexer_.join();}if(hwnd_)DestroyWindow(hwnd_);}
  void open(HINSTANCE instance,HWND owner,std::function<void()> timer_done){
    timer_done_=std::move(timer_done);
    if(hwnd_){ShowWindow(hwnd_,SW_SHOW);SetForegroundWindow(hwnd_);SetFocus(search_);return;}
    WNDCLASSW wc{};wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"NativeIslandUtilities";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_WINDOW+1);
    if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return;
    hwnd_=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,L"NativeIsland · Hızlı Araçlar",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,640,610,owner,nullptr,instance,this);
    if(!hwnd_)return;
    load_note();
    layout();
    ShowWindow(hwnd_,SW_SHOW);SetForegroundWindow(hwnd_);SetFocus(search_);
    refresh_index();
  }
  bool translate(MSG& msg){
    if(!visible()||(msg.hwnd!=hwnd_&&!IsChild(hwnd_,msg.hwnd)))return false;
    if(msg.message==WM_KEYDOWN){
      if(msg.wParam=='D'&&(GetKeyState(VK_CONTROL)&0x8000)&&(msg.hwnd==results_||msg.hwnd==search_)){favorite();return true;}
      if(msg.wParam==VK_ESCAPE){ShowWindow(hwnd_,SW_HIDE);return true;}
      if(msg.wParam==VK_RETURN&&(msg.hwnd==search_||msg.hwnd==results_)){launch();return true;}
      if(msg.wParam==VK_RETURN&&msg.hwnd==formula_){calculate();return true;}
      if(msg.wParam==VK_DOWN&&msg.hwnd==search_){SetFocus(results_);return true;}
      if(msg.wParam=='S'&&(GetKeyState(VK_CONTROL)&0x8000)){save_note();return true;}
    }
    return IsDialogMessageW(hwnd_,&msg)!=FALSE;
  }
private:
  enum : int { Favorite=100,Search=101,Results,Launch,Refresh,Note,Save,Formula,Calculate,Minutes,Start,Stop,Wifi,Bluetooth,Display,Sound,Calculator,SearchLabel,NoteLabel,MathLabel,TimerLabel,Status };
  static constexpr UINT indexed=WM_APP+30;
  using Entry=LauncherEntry;
  unsigned long long sequence_{};
  static std::wstring lower(std::wstring s){if(!s.empty())CharLowerBuffW(s.data(),static_cast<DWORD>(s.size()));return s;}
  static std::wstring get_text(HWND h){int n=GetWindowTextLengthW(h);std::wstring s(static_cast<size_t>(n)+1,L'\0');GetWindowTextW(h,s.data(),n+1);s.resize(static_cast<size_t>(n));return s;}
  HWND control(const wchar_t* cls,const wchar_t* title,DWORD style,int id,DWORD ex=0){
    HWND h=CreateWindowExW(ex,cls,title,WS_CHILD|WS_VISIBLE|style,0,0,0,0,hwnd_,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),GetModuleHandleW(nullptr),nullptr);
    if(h)SendMessageW(h,WM_SETFONT,reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)),TRUE);
    return h;
  }
  void create_controls(){
    control(L"STATIC",L"Uygulamalar · Ctrl+D favori · Son kullanılanlar bu oturumda",0,SearchLabel);
    search_=control(L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL,Search,WS_EX_CLIENTEDGE);
    SendMessageW(search_,EM_SETLIMITTEXT,128,0);
    results_=control(L"LISTBOX",L"",WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,Results,WS_EX_CLIENTEDGE);
    control(L"BUTTON",L"★ Favori (Ctrl+D)",WS_TABSTOP,Favorite);
    control(L"BUTTON",L"Aç",WS_TABSTOP,Launch);control(L"BUTTON",L"Yenile",WS_TABSTOP,Refresh);
    control(L"STATIC",L"Yerel not · Ctrl+S ile kaydet",0,NoteLabel);
    note_=control(L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_WANTRETURN,Note,WS_EX_CLIENTEDGE);
    SendMessageW(note_,EM_SETLIMITTEXT,32768,0);control(L"BUTTON",L"Notu kaydet",WS_TABSTOP,Save);
    control(L"STATIC",L"Hesap makinesi (+ - * / ve parantez)",0,MathLabel);
    formula_=control(L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL,Formula,WS_EX_CLIENTEDGE);
    SendMessageW(formula_,EM_SETLIMITTEXT,128,0);control(L"BUTTON",L"Hesapla",WS_TABSTOP,Calculate);
    control(L"STATIC",L"Zamanlayıcı (dakika)",0,TimerLabel);
    minutes_=control(L"EDIT",L"25",WS_TABSTOP|ES_NUMBER,Minutes,WS_EX_CLIENTEDGE);
    SendMessageW(minutes_,EM_SETLIMITTEXT,3,0);
    control(L"BUTTON",L"Başlat",WS_TABSTOP,Start);control(L"BUTTON",L"Durdur",WS_TABSTOP,Stop);
    control(L"BUTTON",L"Wi-Fi",WS_TABSTOP,Wifi);control(L"BUTTON",L"Bluetooth",WS_TABSTOP,Bluetooth);
    control(L"BUTTON",L"Ekran",WS_TABSTOP,Display);control(L"BUTTON",L"Ses",WS_TABSTOP,Sound);
    control(L"BUTTON",L"Windows Hesap Makinesi",WS_TABSTOP,Calculator);
    status_=control(L"STATIC",L"",SS_LEFT,Status);
  }
  void layout(){
    const UINT dpi=GetDpiForWindow(hwnd_);auto scale=[dpi](int n){return MulDiv(n,static_cast<int>(dpi),96);};
    auto place=[&](int id,int x,int y,int w,int h){MoveWindow(GetDlgItem(hwnd_,id),scale(x),scale(y),scale(w),scale(h),TRUE);};
    place(SearchLabel,16,12,580,20);place(Search,16,34,440,27);place(Refresh,464,34,112,27);
    place(Results,16,67,560,114);place(Favorite,16,187,170,27);place(Launch,464,187,112,27);
    place(NoteLabel,16,220,560,20);place(Note,16,242,560,100);place(Save,440,348,136,27);
    place(MathLabel,16,383,560,20);place(Formula,16,405,440,27);place(Calculate,464,405,112,27);
    place(TimerLabel,16,441,250,22);place(Minutes,16,465,72,27);place(Start,96,465,96,27);place(Stop,200,465,96,27);
    place(Wifi,16,504,75,27);place(Bluetooth,99,504,88,27);place(Display,195,504,75,27);place(Sound,278,504,75,27);place(Calculator,361,504,215,27);
    place(Status,16,539,560,42);
    RECT rect{0,0,scale(600),scale(590)};AdjustWindowRectExForDpi(&rect,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,FALSE,WS_EX_TOOLWINDOW,dpi);
    SetWindowPos(hwnd_,nullptr,0,0,rect.right-rect.left,rect.bottom-rect.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
  }
  void status(const std::wstring& s){SetWindowTextW(status_,s.c_str());}
  void refresh_index(){
    if(indexing_)return;
    if(indexer_.joinable())indexer_.join();
    indexing_=true;EnableWindow(GetDlgItem(hwnd_,Refresh),FALSE);status(L"Başlat menüsü taranıyor…");
    const HWND target=hwnd_;
    indexer_=std::jthread([this,target](std::stop_token stop){
      const HRESULT apartment=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
      std::vector<Entry> found;
      try{
        for(const auto& id:{FOLDERID_Programs,FOLDERID_CommonPrograms}){
          PWSTR raw=nullptr;const HRESULT hr=SHGetKnownFolderPath(id,KF_FLAG_DEFAULT,nullptr,&raw);
          std::filesystem::path root;if(SUCCEEDED(hr)&&raw)root=raw;CoTaskMemFree(raw);if(root.empty())continue;
          std::error_code ec;
          std::filesystem::recursive_directory_iterator it(root,std::filesystem::directory_options::skip_permission_denied,ec),end;
          while(!ec&&it!=end&&!stop.stop_requested()&&found.size()<2000){
            const auto p=it->path();auto ext=lower(p.extension().wstring());
            if(ext==L".lnk"||ext==L".appref-ms"){std::error_code type_error;if(it->is_regular_file(type_error))found.push_back({p.stem().wstring(),p.wstring()});}
            it.increment(ec);
          }
        }
        if(SUCCEEDED(apartment)){
          using Microsoft::WRL::ComPtr;
          ComPtr<IShellItem> apps;
          ComPtr<IEnumShellItems> items;
          if(SUCCEEDED(SHGetKnownFolderItem(FOLDERID_AppsFolder,KF_FLAG_DEFAULT,nullptr,IID_PPV_ARGS(apps.GetAddressOf()))) &&
             SUCCEEDED(apps->BindToHandler(nullptr,BHID_EnumItems,IID_PPV_ARGS(items.GetAddressOf())))){
            while(!stop.stop_requested() && found.size()<4096){
              ComPtr<IShellItem> item;
              if(items->Next(1,item.GetAddressOf(),nullptr)!=S_OK)break;
              auto display=[&](SIGDN kind){
                PWSTR raw=nullptr;
                if(FAILED(item->GetDisplayName(kind,&raw))||!raw)return std::wstring{};
                std::unique_ptr<wchar_t,decltype(&CoTaskMemFree)> guard(raw,CoTaskMemFree);
                return std::wstring(raw);
              };
              auto id=display(SIGDN_PARENTRELATIVEPARSING);
              if(id.find(L'!')==std::wstring::npos || id.find_first_of(L"/\\:")!=std::wstring::npos)continue;
              auto name=display(SIGDN_NORMALDISPLAY);
              if(!name.empty())found.push_back({name+L" (Store)",L"shell:AppsFolder\\"+id});
            }
          }
        }
      }catch(...){}
      try{
        for(auto& entry:found)entry.key=lower(entry.name);
        std::sort(found.begin(),found.end(),[](const Entry& a,const Entry& b){return a.key<b.key;});
      }catch(...){/* Keep any usable entries already found. */}
      if(SUCCEEDED(apartment))CoUninitialize();
      if(stop.stop_requested())return;
      {std::scoped_lock lock(index_mutex_);pending_=std::move(found);}
      PostMessageW(target,indexed,0,0);
    });
  }
  void filter(){
    SendMessageW(results_,LB_RESETCONTENT,0,0);matches_.clear();auto query=lower(get_text(search_));
    SendMessageW(results_,WM_SETREDRAW,FALSE,0);
    for(auto i:rank_launcher(entries_,query)){
      auto label=(entries_[i].favorite?L"★ ":L"")+entries_[i].name;
      const auto row=SendMessageW(results_,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));
      if(row!=LB_ERR&&row!=LB_ERRSPACE)matches_.push_back(i);
    }
    SendMessageW(results_,WM_SETREDRAW,TRUE,0);
    InvalidateRect(results_,nullptr,TRUE);
    if(!matches_.empty())SendMessageW(results_,LB_SETCURSEL,0,0);
  }
  void favorite(){
    auto row=static_cast<size_t>(SendMessageW(results_,LB_GETCURSEL,0,0));
    if(row>=matches_.size())return;
    auto& entry=entries_[matches_[row]];
    entry.favorite=!entry.favorite;
    filter();
  }
  void accept_index(){
    std::vector<Entry> next;
    {std::scoped_lock lock(index_mutex_);next.swap(pending_);}
    for(const auto& old:entries_)if(old.favorite||old.used)
      for(auto& e:next)if(e.path==old.path){e.favorite=old.favorite;e.used=old.used;break;}
    entries_.swap(next);
  }
  void launch(){
    auto row=SendMessageW(results_,LB_GETCURSEL,0,0);if(row==LB_ERR||static_cast<size_t>(row)>=matches_.size())return;
    if(reinterpret_cast<INT_PTR>(ShellExecuteW(hwnd_,L"open",entries_[matches_[static_cast<size_t>(row)]].path.c_str(),nullptr,nullptr,SW_SHOWNORMAL))>32){entries_[matches_[static_cast<size_t>(row)]].used=++sequence_;ShowWindow(hwnd_,SW_HIDE);filter();}
    else status(L"Uygulama açılamadı.");
  }
  std::filesystem::path note_path(){return Config::path().parent_path()/L"quick-note.utf8";}
  void load_note(){
    try{
      std::error_code ec;auto path=note_path();auto size=std::filesystem::file_size(path,ec);
      if(ec||size>131072)return;
      std::ifstream in(path,std::ios::binary);std::string bytes(static_cast<size_t>(size),'\0');
      if(!in.read(bytes.data(),static_cast<std::streamsize>(size))||bytes.empty())return;
      int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),static_cast<int>(bytes.size()),nullptr,0);
      if(n<=0||n>32768)return;std::wstring value(static_cast<size_t>(n),L'\0');
      if(MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),static_cast<int>(bytes.size()),value.data(),n))SetWindowTextW(note_,value.c_str());
    }catch(...){status(L"Not yüklenemedi.");}
  }
  void save_note(){
    try{
      const auto value=get_text(note_);int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),nullptr,0,nullptr,nullptr);
      if(n<=0&&!value.empty()){status(L"Not kodlanamadı.");return;}
      std::string bytes(static_cast<size_t>(n),'\0');
      if(n&&!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),bytes.data(),n,nullptr,nullptr)){status(L"Not kodlanamadı.");return;}
      auto path=note_path();std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec){status(L"Not klasörü oluşturulamadı.");return;}
      auto tmp=path;tmp+=L".tmp";std::ofstream out(tmp,std::ios::binary|std::ios::trunc);out.write(bytes.data(),static_cast<std::streamsize>(bytes.size()));out.flush();bool ok=out.good();out.close();
      if(!ok||!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){status(L"Not kaydedilemedi.");return;}
      status(L"Not yerel olarak kaydedildi.");
    }catch(...){status(L"Not kaydedilemedi.");}
  }
  void calculate(){
    auto value=UtilityMath::calculate(get_text(formula_));if(!value){status(L"Geçersiz işlem veya sıfıra bölme.");return;}
    std::wostringstream out;out<<std::setprecision(12)<<*value;status(L"Sonuç: "+out.str());
  }
  void start_timer(){
    BOOL valid=FALSE;UINT minutes=GetDlgItemInt(hwnd_,Minutes,&valid,FALSE);
    if(!valid||minutes<1||minutes>180){status(L"1–180 dakika girin.");return;}
    deadline_=std::chrono::steady_clock::now()+std::chrono::minutes(minutes);
    if(!SetTimer(hwnd_,1,1000,nullptr)){running_=false;status(L"Zamanlayıcı başlatılamadı.");return;}
    running_=true;tick();
  }
  void tick(){
    if(!running_)return;
    auto left=std::chrono::ceil<std::chrono::seconds>(deadline_-std::chrono::steady_clock::now()).count();
    if(left<=0){running_=false;KillTimer(hwnd_,1);status(L"Süre tamamlandı.");if(timer_done_)timer_done_();return;}
    status(L"Kalan süre: "+std::to_wstring(left/60)+L" dk "+std::to_wstring(left%60)+L" sn");
  }
  void settings(const wchar_t* uri){if(reinterpret_cast<INT_PTR>(ShellExecuteW(hwnd_,L"open",uri,nullptr,nullptr,SW_SHOWNORMAL))<=32)status(L"Windows ayarı açılamadı.");}
  static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    auto* self=reinterpret_cast<UtilityWindow*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(msg==WM_NCCREATE){self=static_cast<UtilityWindow*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);self->hwnd_=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(self));}
    if(!self)return DefWindowProcW(hwnd,msg,wp,lp);
    switch(msg){
    case WM_CREATE:self->create_controls();return 0;
    case WM_CLOSE:ShowWindow(hwnd,SW_HIDE);return 0;
    case WM_DPICHANGED:{const auto* r=reinterpret_cast<const RECT*>(lp);SetWindowPos(hwnd,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);self->layout();return 0;}
    case indexed:{self->accept_index();self->indexing_=false;EnableWindow(GetDlgItem(hwnd,Refresh),TRUE);self->filter();self->status(std::to_wstring(self->entries_.size())+L" kısayol bulundu.");return 0;}
    case WM_TIMER:if(wp==1){self->tick();return 0;}break;
    case WM_COMMAND:
      switch(LOWORD(wp)){
      case Search:if(HIWORD(wp)==EN_CHANGE)self->filter();break;
      case Results:if(HIWORD(wp)==LBN_DBLCLK)self->launch();break;
      case Favorite:self->favorite();break;case Launch:self->launch();break;case Refresh:self->refresh_index();break;
      case Save:self->save_note();break;case Calculate:self->calculate();break;
      case Start:self->start_timer();break;case Stop:self->running_=false;KillTimer(hwnd,1);self->status(L"Zamanlayıcı durduruldu.");break;
      case Wifi:self->settings(L"ms-settings:network-wifi");break;case Bluetooth:self->settings(L"ms-settings:bluetooth");break;
      case Display:self->settings(L"ms-settings:display");break;case Sound:self->settings(L"ms-settings:sound");break;
      case Calculator:self->settings(L"calculator:");break;
      }return 0;
    case WM_DESTROY:KillTimer(hwnd,1);self->running_=false;self->hwnd_=nullptr;return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
  }
  HWND hwnd_{},search_{},results_{},note_{},formula_{},minutes_{},status_{};
  std::jthread indexer_;std::mutex index_mutex_;std::vector<Entry> pending_,entries_;std::vector<size_t> matches_;
  bool indexing_{},running_{};std::chrono::steady_clock::time_point deadline_{};std::function<void()> timer_done_;
};
}
