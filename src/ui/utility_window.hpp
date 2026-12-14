#pragma once
#include "files/png_batch.hpp"
#include "services/focus_cycle.hpp"
#include "ui/strings.hpp"
#include "services/weather.hpp"
#include "files/preview.hpp"
#include "services/file_search.hpp"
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
  void close(){if(converter_.joinable()){converter_.request_stop();converter_.join();}if(weather_worker_.joinable()){weather_worker_.request_stop();weather_worker_.join();}if(file_worker_.joinable()){file_worker_.request_stop();file_worker_.join();busy_=false;}if(hwnd_&&dirty_)save_note();if(indexer_.joinable()){indexer_.request_stop();indexer_.join();}if(hwnd_)DestroyWindow(hwnd_);}
  void open(HINSTANCE instance,HWND owner,std::function<void()> timer_done){
    timer_done_=std::move(timer_done);
    if(hwnd_){ShowWindow(hwnd_,SW_SHOW);SetForegroundWindow(hwnd_);SetFocus(search_);return;}
    WNDCLASSW wc{};wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"NativeIslandUtilities";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_WINDOW+1);
    if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return;
    hwnd_=CreateWindowExW(WS_EX_TOOLWINDOW,wc.lpszClassName,strings::msg_nativeisland_quick_tools(),WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,640,610,owner,nullptr,instance,this);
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
      if(msg.wParam==VK_SPACE&&msg.hwnd==results_&&!paths_.empty()){
        auto row=static_cast<size_t>(SendMessageW(results_,LB_GETCURSEL,0,0));
        if(row<paths_.size())preview_.open(hwnd_,paths_[row]);
        return true;
      }
      if(msg.wParam==VK_ESCAPE){ShowWindow(hwnd_,SW_HIDE);return true;}
      if(msg.wParam==VK_RETURN&&(msg.hwnd==search_||msg.hwnd==results_)){launch();return true;}
      if(msg.wParam==VK_RETURN&&msg.hwnd==formula_){calculate();return true;}
      if(msg.wParam==VK_DOWN&&msg.hwnd==search_){SetFocus(results_);return true;}
      if(msg.wParam=='S'&&(GetKeyState(VK_CONTROL)&0x8000)){save_note();return true;}
    }
    return IsDialogMessageW(hwnd_,&msg)!=FALSE;
  }
private:
  enum : int { Favorite=100,Search=101,Results,Launch,Refresh,Note,Save,Formula,Calculate,Minutes,Start,Stop,Wifi,Bluetooth,Display,Sound,Calculator,SearchLabel,NoteLabel,MathLabel,TimerLabel,Status,Slot,Watch,ResetWatch,WatchTime,City,Weather,Focus,Convert };
  static constexpr UINT indexed=WM_APP+30;
  FilePreview preview_;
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
    control(L"STATIC",strings::msg_apps_ctrl_d_to_favorite_start_with_to_find_files(),0,SearchLabel);
    search_=control(L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL,Search,WS_EX_CLIENTEDGE);
    SendMessageW(search_,EM_SETLIMITTEXT,128,0);
    results_=control(L"LISTBOX",L"",WS_TABSTOP|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,Results,WS_EX_CLIENTEDGE);
    control(L"BUTTON",L"JPEG / BMP → PNG",WS_TABSTOP,Convert);
    control(L"BUTTON",strings::msg_favorite_ctrl_d(),WS_TABSTOP,Favorite);
    control(L"BUTTON",strings::msg_open(),WS_TABSTOP,Launch);control(L"BUTTON",strings::msg_refresh(),WS_TABSTOP,Refresh);
    control(L"STATIC",strings::msg_local_note_autosave_ctrl_s(),0,NoteLabel);
    auto slot=control(L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST,Slot);
    for(auto label:{strings::msg_note_1(),strings::msg_note_2(),strings::msg_note_3(),strings::msg_note_4()})
      SendMessageW(slot,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(label));
    SendMessageW(slot,CB_SETCURSEL,0,0);
    note_=control(L"EDIT",L"",WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_WANTRETURN,Note,WS_EX_CLIENTEDGE);
    SendMessageW(note_,EM_SETLIMITTEXT,32768,0);control(L"BUTTON",strings::msg_save_note(),WS_TABSTOP,Save);
    control(L"STATIC",strings::msg_calculator_and_parentheses(),0,MathLabel);
    formula_=control(L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL,Formula,WS_EX_CLIENTEDGE);
    SendMessageW(formula_,EM_SETLIMITTEXT,128,0);control(L"BUTTON",strings::msg_calculate(),WS_TABSTOP,Calculate);
    control(L"STATIC",strings::msg_timer_minutes(),0,TimerLabel);
    control(L"BUTTON",L"Pomodoro · 25/5",WS_TABSTOP,Focus);
    minutes_=control(L"EDIT",L"25",WS_TABSTOP|ES_NUMBER,Minutes,WS_EX_CLIENTEDGE);
    SendMessageW(minutes_,EM_SETLIMITTEXT,3,0);
    control(L"BUTTON",strings::msg_start(),WS_TABSTOP,Start);control(L"BUTTON",strings::msg_stop(),WS_TABSTOP,Stop);
    control(L"BUTTON",strings::msg_wi_fi_setup(),WS_TABSTOP,Wifi);control(L"BUTTON",strings::msg_bt_setup(),WS_TABSTOP,Bluetooth);
    control(L"BUTTON",strings::msg_display(),WS_TABSTOP,Display);control(L"BUTTON",strings::msg_sound(),WS_TABSTOP,Sound);
    control(L"BUTTON",strings::msg_windows_calculator(),WS_TABSTOP,Calculator);
    control(L"BUTTON",strings::msg_stopwatch(),WS_TABSTOP,Watch);
    control(L"BUTTON",strings::msg_reset(),WS_TABSTOP,ResetWatch);
    control(L"STATIC",L"0:00",0,WatchTime);
    auto city=control(L"COMBOBOX",L"",WS_TABSTOP|CBS_DROPDOWNLIST,City);
    for(auto name:weather::cities)SendMessageW(city,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(name));
    SendMessageW(city,CB_SETCURSEL,0,0);
    control(L"BUTTON",turkish()?L"Hava durumu":L"Weather",WS_TABSTOP,Weather);
    status_=control(L"STATIC",L"",SS_LEFT,Status);
  }
  void layout(){
    const UINT dpi=GetDpiForWindow(hwnd_);auto scale=[dpi](int n){return MulDiv(n,static_cast<int>(dpi),96);};
    auto place=[&](int id,int x,int y,int w,int h){MoveWindow(GetDlgItem(hwnd_,id),scale(x),scale(y),scale(w),scale(h),TRUE);};
    place(SearchLabel,16,12,580,20);place(Search,16,34,440,27);place(Refresh,464,34,112,27);
    place(Results,16,67,560,114);place(Favorite,16,187,170,27);place(Convert,196,187,184,27);place(Launch,464,187,112,27);
    place(NoteLabel,16,220,410,20);place(Slot,16,348,140,120);place(Note,16,242,560,100);place(Save,440,348,136,27);
    place(City,168,348,135,160);place(Weather,310,348,120,27);
    place(MathLabel,16,383,560,20);place(Formula,16,405,440,27);place(Calculate,464,405,112,27);
    place(Focus,166,437,130,25);place(TimerLabel,16,441,145,22);place(Minutes,16,465,72,27);place(Start,96,465,96,27);place(Stop,200,465,96,27);
    place(Watch,305,465,105,27);place(ResetWatch,415,465,75,27);place(WatchTime,496,470,90,22);
    place(Wifi,16,504,75,27);place(Bluetooth,99,504,88,27);place(Display,195,504,75,27);place(Sound,278,504,75,27);place(Calculator,361,504,215,27);
    place(Status,16,539,560,42);
    RECT rect{0,0,scale(600),scale(590)};AdjustWindowRectExForDpi(&rect,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,FALSE,WS_EX_TOOLWINDOW,dpi);
    SetWindowPos(hwnd_,nullptr,0,0,rect.right-rect.left,rect.bottom-rect.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);
  }
  void status(const std::wstring& s){SetWindowTextW(status_,s.c_str());}
  void refresh_index(){
    if(indexing_)return;
    if(indexer_.joinable())indexer_.join();
    indexing_=true;EnableWindow(GetDlgItem(hwnd_,Refresh),FALSE);status(strings::msg_scanning_start_menu());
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
  static constexpr UINT files_ready=WM_APP+31;
  std::jthread file_worker_;
  bool busy_{};
  std::wstring requested_;
  std::optional<std::vector<std::wstring>> response_;
  std::vector<std::wstring> paths_;

  void start_files(){
    KillTimer(hwnd_,4);
    auto query=get_text(search_);
    if(busy_||!visible()||!query.starts_with(L"/")||query.size()<3)return;
    requested_=query;
    busy_=true;
    status(L"Windows Search…");
    try{
      file_worker_=std::jthread([this,target=hwnd_,query](std::stop_token stop){
        const auto hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        response_.reset();
        if(SUCCEEDED(hr)){
          try{response_=search_files(query.substr(1),stop);}catch(...){}
          CoUninitialize();
        }
        PostMessageW(target,files_ready,0,0);
      });
    }catch(...){busy_=false;status(strings::msg_search_could_not_start());}
  }
  void finish_files(){
    if(!busy_)return;
    file_worker_.join();
    busy_=false;
    if(!visible())return;
    if(requested_!=get_text(search_)||file_worker_.get_stop_token().stop_requested()){
      start_files();return;
    }
    if(!response_){status(strings::msg_windows_search_unavailable());return;}
    SendMessageW(results_,LB_RESETCONTENT,0,0);
    paths_.clear();
    for(auto& path:*response_){
      if(SendMessageW(results_,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(path.c_str()))>=0)
        paths_.push_back(std::move(path));
    }
    if(!paths_.empty())SendMessageW(results_,LB_SETCURSEL,0,0);
    status(paths_.empty()?strings::msg_no_matches_in_the_index():strings::msg_space_to_preview_enter_to_reveal_in_folder());
  }
  void reveal(){
    auto row=static_cast<size_t>(SendMessageW(results_,LB_GETCURSEL,0,0));
    if(row>=paths_.size())return;
    auto item=ILCreateFromPathW(paths_[row].c_str());
    auto hr=item?SHOpenFolderAndSelectItems(item,0,nullptr,0):E_FAIL;
    if(item)ILFree(item);
    if(FAILED(hr))status(strings::msg_could_not_open_file_location());
    else ShowWindow(hwnd_,SW_HIDE);
  }
  void filter(){
    SendMessageW(results_,LB_RESETCONTENT,0,0);matches_.clear();auto query=lower(get_text(search_));
    KillTimer(hwnd_,4);
    if(busy_)file_worker_.request_stop();
    paths_.clear();
    bool files=query.starts_with(L"/");
    SetDlgItemTextW(hwnd_,Launch,files?strings::msg_show_in_folder():strings::msg_open());
    EnableWindow(GetDlgItem(hwnd_,Favorite),!files);
    if(files){
      if(query.size()>=3)SetTimer(hwnd_,4,250,nullptr);
      else status(strings::msg_type_at_least_two_characters());
      return;
    }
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
    if(get_text(search_).starts_with(L"/")){reveal();return;}
    auto row=SendMessageW(results_,LB_GETCURSEL,0,0);if(row==LB_ERR||static_cast<size_t>(row)>=matches_.size())return;
    if(reinterpret_cast<INT_PTR>(ShellExecuteW(hwnd_,L"open",entries_[matches_[static_cast<size_t>(row)]].path.c_str(),nullptr,nullptr,SW_SHOWNORMAL))>32){entries_[matches_[static_cast<size_t>(row)]].used=++sequence_;ShowWindow(hwnd_,SW_HIDE);filter();}
    else status(strings::msg_could_not_launch_the_application());
  }
  int slot_{};
  bool dirty_{},loading_{};
  std::filesystem::path note_path(){
    auto name=slot_?L"quick-note-"+std::to_wstring(slot_+1)+L".utf8":std::wstring(L"quick-note.utf8");
    return Config::path().parent_path()/name;
  }
  void load_note(){
    loading_=true;
    KillTimer(hwnd_,2);
    SendMessageW(note_,EM_SETREADONLY,TRUE,0);
    SetWindowTextW(note_,L"");
    try{
      auto path=note_path();
      std::wstring value;
      if(std::filesystem::exists(path)){
        auto size=std::filesystem::file_size(path);
        if(size>131072)throw std::runtime_error("limit");
        std::ifstream in(path,std::ios::binary);
        std::string bytes(static_cast<size_t>(size),'\0');
        if(!in.read(bytes.data(),static_cast<std::streamsize>(size))||bytes.find('\0')!=bytes.npos)
          throw std::runtime_error("read");
        if(size){
          value.resize(32768);
          int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes.data(),int(size),value.data(),32768);
          if(!n)throw std::runtime_error("encoding");
          value.resize(n);
        }
      }
      if(SetWindowTextW(note_,value.c_str()))SendMessageW(note_,EM_SETREADONLY,FALSE,0);
    }catch(...){status(strings::msg_could_not_read_this_note_editing_disabled());}
    loading_=false;
  }
  void change_slot(){
    if(dirty_)save_note();
    HWND box=GetDlgItem(hwnd_,Slot);
    auto selected=SendMessageW(box,CB_GETCURSEL,0,0);
    if(dirty_||selected==CB_ERR){SendMessageW(box,CB_SETCURSEL,slot_,0);return;}
    slot_=static_cast<int>(selected);
    load_note();
  }
  using Clock=std::chrono::steady_clock;
  Clock::time_point started_{};
  Clock::duration elapsed_{};
  bool watching_{};
  void show_watch(){
    auto total=elapsed_+(watching_?Clock::now()-started_:Clock::duration{});
    auto seconds=std::chrono::duration_cast<std::chrono::seconds>(total).count();
    auto label=std::to_wstring(seconds/60)+(seconds%60<10?L":0":L":")+std::to_wstring(seconds%60);
    SetDlgItemTextW(hwnd_,WatchTime,label.c_str());
  }
  void toggle_watch(bool reset){
    KillTimer(hwnd_,3);
    if(watching_)elapsed_+=Clock::now()-started_;
    if(reset)elapsed_={};
    watching_=!reset&&!watching_;
    if(watching_){
      started_=Clock::now();
      if(!SetTimer(hwnd_,3,1000,nullptr))watching_=false;
    }
    SetDlgItemTextW(hwnd_,Watch,watching_?strings::msg_pause():strings::msg_stopwatch());
    show_watch();
  }
  void save_note(){
    KillTimer(hwnd_,2);
    if(!dirty_)return;
    try{
      const auto value=get_text(note_);int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),nullptr,0,nullptr,nullptr);
      if(n<=0&&!value.empty()){status(strings::msg_could_not_encode_note());return;}
      std::string bytes(static_cast<size_t>(n),'\0');
      if(n&&!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,value.data(),static_cast<int>(value.size()),bytes.data(),n,nullptr,nullptr)){status(strings::msg_could_not_encode_note());return;}
      auto path=note_path();std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec){status(strings::msg_could_not_create_notes_folder());return;}
      auto tmp=path;tmp+=L".tmp";std::ofstream out(tmp,std::ios::binary|std::ios::trunc);out.write(bytes.data(),static_cast<std::streamsize>(bytes.size()));out.flush();bool ok=out.good();out.close();
      if(!ok||!out||!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){status(strings::msg_could_not_save_note());return;}
      dirty_=false;status(strings::msg_note_saved_locally());
    }catch(...){status(strings::msg_could_not_save_note());}
  }
  static constexpr UINT weather_ready=WM_APP+33;
  std::jthread weather_worker_;
  std::wstring weather_text_,weather_city_;
  std::chrono::steady_clock::time_point retry_{};
  bool turkish()const{return PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_TURKISH;}
  void request_weather(){
    if(weather_worker_.joinable())return;
    const auto city=static_cast<size_t>(SendDlgItemMessageW(hwnd_,City,CB_GETCURSEL,0,0));
    if(city>=weather::cities.size())return;
    const bool tr=turkish();
    if(Clock::now()<retry_){status(tr?L"Lütfen biraz bekleyin.":L"Please wait before requesting again.");return;}
    if(MessageBoxW(hwnd_,tr?
        L"MET Norway seçilen şehrin merkez koordinatlarını ve IP adresinizi görebilir. Tahmin yerel olarak saklanır. Devam edilsin mi?":
        L"MET Norway can see your IP address and the selected city center coordinates. The forecast is cached locally. Continue?",
        L"MET Norway · CC BY 4.0",MB_YESNO|MB_DEFBUTTON2|MB_ICONINFORMATION)!=IDYES)return;
    weather_city_=weather::cities[city];
    retry_=Clock::now()+std::chrono::seconds(30);
    try{
      weather_worker_=std::jthread([this,target=hwnd_,city,tr](std::stop_token stop){
        auto hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        weather_text_.clear();
        if(SUCCEEDED(hr)){
          try{weather_text_=weather::load(city,tr,stop);}catch(...){}
          CoUninitialize();
        }
        PostMessageW(target,weather_ready,0,0);
      });
      EnableWindow(GetDlgItem(hwnd_,Weather),FALSE);
    }catch(...){status(tr?L"Tahmin alınamadı.":L"Forecast unavailable.");}
  }
  void present_weather(){
    if(!weather_worker_.joinable())return;
    weather_worker_.join();
    EnableWindow(GetDlgItem(hwnd_,Weather),TRUE);
    if(!visible())return;
    ClipboardEntry report;
    report.text=weather_text_.empty()?(turkish()?L"Tahmin alınamadı.":L"Forecast unavailable."):weather_text_;
    show_clipboard_preview(GetModuleHandleW(nullptr),hwnd_,report,weather_city_.c_str());
  }
  static constexpr UINT batch_progress=WM_APP+35,batch_done=WM_APP+36;
  std::jthread converter_;
  void convert(){
    if(converter_.joinable()){
      converter_.request_stop();
      EnableWindow(GetDlgItem(hwnd_,Convert),FALSE);
      return;
    }
    ComPtr<IFileOpenDialog> picker;
    if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,
        __uuidof(IFileOpenDialog),reinterpret_cast<void**>(picker.put()))))return;
    FILEOPENDIALOGOPTIONS options{};
    COMDLG_FILTERSPEC types[]{{L"JPEG / BMP",L"*.jpg;*.jpeg;*.bmp"}};
    if(FAILED(picker->GetOptions(&options))||
       FAILED(picker->SetOptions(options|FOS_ALLOWMULTISELECT|FOS_FORCEFILESYSTEM|FOS_FILEMUSTEXIST))||
       FAILED(picker->SetFileTypes(1,types))||FAILED(picker->Show(hwnd_)))return;
    ComPtr<IShellItemArray> items;
    DWORD count{};
    if(FAILED(picker->GetResults(items.put()))||FAILED(items->GetCount(&count))||!count)return;
    if(count>32){status(turkish()?L"En fazla 32 dosya seçin.":L"Select up to 32 files.");return;}
    std::vector<std::filesystem::path> files;
    for(DWORD i=0;i<count;++i){
      ComPtr<IShellItem> item;
      PWSTR raw{};
      if(FAILED(items->GetItemAt(i,item.put()))||FAILED(item->GetDisplayName(SIGDN_FILESYSPATH,&raw)))return;
      std::unique_ptr<wchar_t,decltype(&CoTaskMemFree)> path(raw,CoTaskMemFree);
      files.emplace_back(raw);
    }
    auto prompt=turkish()?L"Her kaynağın yanına .png eklensin mi? Mevcut dosyalar korunur.":L"Save .png copies beside the originals? Existing files will be skipped.";
    if(MessageBoxW(hwnd_,prompt,L"PNG",MB_YESNO|MB_DEFBUTTON2)!=IDYES)return;
    converter_=std::jthread([files=std::move(files),target=hwnd_](std::stop_token stop){
      auto hr=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
      size_t saved=0;
      if(SUCCEEDED(hr)){
        saved=png_batch(files,stop,[target](size_t index,size_t total){
          PostMessageW(target,batch_progress,index,static_cast<LPARAM>(total));
        });
        CoUninitialize();
      }
      PostMessageW(target,batch_done,saved,static_cast<LPARAM>(files.size()));
    });
    SetDlgItemTextW(hwnd_,Convert,strings::msg_cancel());
  }
  void batch_update(UINT msg,WPARAM saved,LPARAM total){
    if(!converter_.joinable())return;
    auto label=std::to_wstring(saved)+L"/"+std::to_wstring(total);
    if(msg==batch_done){
      bool cancelled=converter_.get_stop_token().stop_requested();
      converter_.join();
      SetDlgItemTextW(hwnd_,Convert,L"JPEG / BMP → PNG");
      EnableWindow(GetDlgItem(hwnd_,Convert),TRUE);
      label+=(turkish()?L" kaydedildi":L" saved");
      if(cancelled)label+=(turkish()?L" · İptal edildi":L" · Cancelled");
    }
    status(L"PNG · "+label);
  }
  void calculate(){
    auto value=UtilityMath::calculate(get_text(formula_));if(!value){status(strings::msg_invalid_calculation_or_division_by_zero());return;}
    std::wostringstream out;out<<std::setprecision(12)<<*value;status(strings::msg_result()+out.str());
  }
  FocusCycle cycle_;
  void start_timer(bool focus=false){
    BOOL valid=FALSE;UINT minutes=GetDlgItemInt(hwnd_,Minutes,&valid,FALSE);
    if(!focus&&(!valid||minutes<1||minutes>180)){status(strings::msg_enter_1_180_minutes());return;}
    if(focus)cycle_.start();else cycle_.stop();
    deadline_=Clock::now()+(focus?cycle_.duration():std::chrono::minutes(minutes));
    if(!SetTimer(hwnd_,1,1000,nullptr)){running_=false;status(strings::msg_timer_could_not_start());return;}
    running_=true;tick();
  }
  void tick(){
    if(!running_)return;
    auto left=std::chrono::ceil<std::chrono::seconds>(deadline_-std::chrono::steady_clock::now()).count();
    if(left<=0){
      while(cycle_.next()){
        deadline_+=cycle_.duration();
        left=std::chrono::ceil<std::chrono::seconds>(deadline_-Clock::now()).count();
        if(left>0)break;
      }
      if(!cycle_.active()){
        running_=false;KillTimer(hwnd_,1);status(strings::msg_time_is_up());
        if(timer_done_)timer_done_();
        return;
      }
      MessageBeep(MB_OK);
    }
    std::wstring label;
    if(cycle_.active()){
      label=cycle_.rest()?(turkish()?L"Mola ":L"Break "):(turkish()?L"Odak ":L"Focus ");
      label+=std::to_wstring(cycle_.round())+L"/4 · ";
    }
    status(label+strings::msg_remaining()+std::to_wstring(left/60)+strings::msg_min()+std::to_wstring(left%60)+strings::msg_sec());
  }
  void settings(const wchar_t* uri){if(reinterpret_cast<INT_PTR>(ShellExecuteW(hwnd_,L"open",uri,nullptr,nullptr,SW_SHOWNORMAL))<=32)status(strings::msg_could_not_open_windows_settings());}
  static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    auto* self=reinterpret_cast<UtilityWindow*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(msg==WM_NCCREATE){self=static_cast<UtilityWindow*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);self->hwnd_=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(self));}
    if(!self)return DefWindowProcW(hwnd,msg,wp,lp);
    switch(msg){
    case WM_CREATE:self->create_controls();return 0;
    case WM_CLOSE:ShowWindow(hwnd,SW_HIDE);return 0;
    case WM_DPICHANGED:{const auto* r=reinterpret_cast<const RECT*>(lp);SetWindowPos(hwnd,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);self->layout();return 0;}
    case indexed:{self->accept_index();self->indexing_=false;EnableWindow(GetDlgItem(hwnd,Refresh),TRUE);self->filter();self->status(std::to_wstring(self->entries_.size())+strings::msg_shortcuts_found());return 0;}
    case batch_progress:case batch_done:self->batch_update(msg,wp,lp);return 0;
    case weather_ready:self->present_weather();return 0;
    case FilePreview::ready:self->preview_.present(hwnd);return 0;
    case files_ready:self->finish_files();return 0;
    case WM_SHOWWINDOW:
      if(!wp){KillTimer(hwnd,4);if(self->busy_)self->file_worker_.request_stop();}
      else if(get_text(self->search_).starts_with(L"/"))self->filter();
      if(!wp)KillTimer(hwnd,3);
      else if(self->watching_){self->show_watch();SetTimer(hwnd,3,1000,nullptr);}
      break;
    case WM_TIMER:
      if(wp==4){self->start_files();return 0;}
      if(wp==2){self->save_note();return 0;}
      if(wp==3){self->show_watch();return 0;}
      if(wp==1){self->tick();return 0;}break;
    case WM_COMMAND:
      switch(LOWORD(wp)){
      case Search:if(HIWORD(wp)==EN_CHANGE)self->filter();break;
      case Results:if(HIWORD(wp)==LBN_DBLCLK)self->launch();break;
      case Favorite:self->favorite();break;case Launch:self->launch();break;case Refresh:self->refresh_index();break;
      case Convert:try{self->convert();}catch(...){MessageBeep(MB_ICONWARNING);}break;
      case Weather:self->request_weather();break;
      case Watch:self->toggle_watch(false);break;
      case ResetWatch:self->toggle_watch(true);break;
      case Slot:if(HIWORD(wp)==CBN_SELCHANGE)self->change_slot();break;
      case Note:if(HIWORD(wp)==EN_CHANGE&&!self->loading_){
        self->dirty_=true;SetTimer(hwnd,2,900,nullptr);
      }break;
      case Save:self->save_note();break;case Calculate:self->calculate();break;
      case Focus:self->start_timer(true);break;
      case Start:self->start_timer();break;case Stop:self->cycle_.stop();self->running_=false;KillTimer(hwnd,1);self->status(strings::msg_timer_stopped());break;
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
