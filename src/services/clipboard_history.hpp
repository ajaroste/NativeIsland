#pragma once
#include "services/clipboard_entry.hpp"
#include <cwctype>
namespace ni {
inline std::vector<size_t> clipboard_matches(const std::vector<ClipboardEntry>& entries,const std::wstring& query){
  static const std::wstring image_label=L"görsel image";
  std::vector<size_t> result;for(size_t i=entries.size();i>0;--i){auto& entry=entries[i-1];const auto& label=entry.image()?image_label:entry.text;
    if(query.empty()||FindNLSStringEx(LOCALE_NAME_USER_DEFAULT,FIND_FROMSTART|NORM_IGNORECASE,label.data(),static_cast<int>(label.size()),query.data(),static_cast<int>(query.size()),nullptr,nullptr,nullptr,0)>=0)result.push_back(i-1);}
  std::stable_sort(result.begin(),result.end(),[&](size_t a,size_t b){return entries[a].pinned&&!entries[b].pinned;});return result;
}
inline bool remember_clip(std::vector<ClipboardEntry>& entries,ClipboardEntry entry){
  if(!entry.image()&&entry.text.empty())return false;
  auto existing=std::find(entries.begin(),entries.end(),entry);
  if(existing!=entries.end()){
    entry.pinned=existing->pinned;
    entries.erase(existing);
  }
  entries.push_back(std::move(entry));
  return true;
}
inline bool expire_clipboard(std::vector<ClipboardEntry>& entries,ULONGLONG now,int minutes,bool pinned_too){
  if(minutes==0)return false;size_t before=entries.size();std::erase_if(entries,[&](auto& entry){return (!entry.pinned||pinned_too)&&now>=entry.created_at&&now-entry.created_at>=static_cast<ULONGLONG>(minutes)*60000;});return before!=entries.size();
}
}
