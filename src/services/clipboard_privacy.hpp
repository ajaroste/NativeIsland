#pragma once
#include <windows.h>
#include <string>
#include <string_view>
#include <vector>

namespace ni {
inline bool excluded_source(std::wstring_view image,const std::vector<std::wstring>& blocked){
  if(blocked.empty())return false;
  if(image.empty())return true;
  image.remove_prefix(image.find_last_of(L"/\\")+1);
  for(auto& name:blocked)
    if(CompareStringOrdinal(image.data(),static_cast<int>(image.size()),name.c_str(),-1,TRUE)==CSTR_EQUAL)return true;
  return false;
}
inline bool clipboard_source_allowed(const std::vector<std::wstring>& blocked){
  if(blocked.empty())return true;
  auto owner=GetClipboardOwner();
  DWORD pid{};
  if(!owner||!GetWindowThreadProcessId(owner,&pid)||!pid)return false;
  HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
  if(!process)return false;
  wchar_t path[4096]{};
  DWORD length=4096;
  BOOL ok=QueryFullProcessImageNameW(process,0,path,&length);
  CloseHandle(process);
  return ok&&!excluded_source({path,length},blocked);
}
}
