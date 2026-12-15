#pragma once
#include <windows.h>
#include <psapi.h>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

namespace ni {
struct AppResource {
  DWORD pid{};
  HWND window{};
  FILETIME created{};
  std::wstring name;
  SIZE_T working_set{};
};
struct ScopedProcess {
  HANDLE handle;
  ~ScopedProcess(){if(handle)CloseHandle(handle);}
};
// Only foreground-capable applications in this desktop. Avoid shell and
// Windows components. Never request write, debug or termination access.
inline bool application_identity(HWND window,AppResource& row){
  if(!IsWindowVisible(window)||GetWindow(window,GW_OWNER)||window==GetShellWindow()||
     !GetWindowTextLengthW(window))return false;
  DWORD pid{};
  if(!GetWindowThreadProcessId(window,&pid)||!pid||pid==GetCurrentProcessId())return false;
  ScopedProcess process{OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid)};
  BOOL critical=TRUE;
  if(!process.handle||!IsProcessCritical(process.handle,&critical)||critical)return false;
  wchar_t path[4096]{},system[MAX_PATH]{};
  DWORD n=4096;
  auto length=GetWindowsDirectoryW(system,MAX_PATH);
  if(!length||length>=MAX_PATH||!QueryFullProcessImageNameW(process.handle,0,path,&n)||
     _wcsnicmp(path,system,length)==0)return false;
  auto filename=wcsrchr(path,L'\\');
  if(!filename||!_wcsicmp(filename+1,L"explorer.exe"))return false;
  FILETIME exit{},kernel{},user{};
  if(!GetProcessTimes(process.handle,&row.created,&exit,&kernel,&user))return false;
  row.pid=pid;row.window=window;row.name=filename+1;
  PROCESS_MEMORY_COUNTERS counters{sizeof(counters)};
  if(GetProcessMemoryInfo(process.handle,&counters,sizeof(counters)))row.working_set=counters.WorkingSetSize;
  return true;
}
inline std::vector<AppResource> resource_snapshot(){
  std::vector<AppResource> rows;
  EnumWindows([](HWND window,LPARAM state)->BOOL{
    auto& list=*reinterpret_cast<std::vector<AppResource>*>(state);
    try{
      AppResource item;
      if(application_identity(window,item)&&item.working_set&&
         std::none_of(list.begin(),list.end(),[&](auto& row){return row.pid==item.pid;}))
        list.push_back(std::move(item));
    }catch(...){return FALSE;}
    return list.size()<512;
  },reinterpret_cast<LPARAM>(&rows));
  std::sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return a.working_set>b.working_set;});
  return rows;
}
inline bool request_app_close(const AppResource& chosen){
  AppResource check;
  if(!application_identity(chosen.window,check)||chosen.pid!=check.pid||
     CompareFileTime(&chosen.created,&check.created)!=0||chosen.name!=check.name)return false;
  return PostMessageW(check.window,WM_CLOSE,0,0)!=FALSE;
}
}
