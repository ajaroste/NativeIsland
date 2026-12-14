#pragma once
#include "services/clipboard_entry.hpp"
#include "services/reminders.hpp"
#include <wincrypt.h>
#include <fstream>

namespace ni {
namespace clip_vault {
struct Blob {
  DATA_BLOB data{};
  ~Blob(){
    if(data.pbData){SecureZeroMemory(data.pbData,data.cbData);LocalFree(data.pbData);}
  }
};
inline bool save(const std::filesystem::path& path,const std::vector<ClipboardEntry>& entries)noexcept{
  try{
    winrt::Windows::Data::Json::JsonArray array;
    size_t total=0;
    for(auto& e:entries)if(e.pinned&&!e.image()&&!e.text.empty()){
      total+=e.text.size();
      if(total>65536)return false;
      array.Append(winrt::Windows::Data::Json::JsonValue::CreateStringValue(e.text));
    }
    if(!total){std::filesystem::remove(path);return true;}
    auto plain=winrt::to_string(array.Stringify());
    DATA_BLOB input{static_cast<DWORD>(plain.size()),reinterpret_cast<BYTE*>(plain.data())};
    Blob encrypted;
    auto ok=CryptProtectData(&input,L"NativeIsland pinned text",nullptr,nullptr,nullptr,
                             CRYPTPROTECT_UI_FORBIDDEN,&encrypted.data);
    SecureZeroMemory(plain.data(),plain.size());
    if(!ok)return false;
    return atomic_user_file(path,std::string(reinterpret_cast<char*>(encrypted.data.pbData),
                                             encrypted.data.cbData),false);
  }catch(...){return false;}
}
inline bool load(const std::filesystem::path& path,std::vector<ClipboardEntry>& entries)noexcept{
  try{
    if(!std::filesystem::exists(path))return true;
    auto size=std::filesystem::file_size(path);
    if(!size||size>524288)return false;
    std::vector<BYTE> buffer(static_cast<size_t>(size));
    std::ifstream in(path,std::ios::binary);
    if(!in.read(reinterpret_cast<char*>(buffer.data()),static_cast<std::streamsize>(size)))return false;
    DATA_BLOB input{static_cast<DWORD>(size),buffer.data()};
    Blob plain;
    if(!CryptUnprotectData(&input,nullptr,nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&plain.data))return false;
    auto text=std::string_view(reinterpret_cast<char*>(plain.data.pbData),plain.data.cbData);
    auto array=winrt::Windows::Data::Json::JsonArray::Parse(winrt::to_hstring(text));
    if(array.Size()>100)return false;
    std::vector<ClipboardEntry> restored;
    size_t total=0;
    for(auto value:array){
      ClipboardEntry entry;
      entry.id=0x100000000ULL+restored.size();
      entry.text=value.GetString();entry.pinned=true;
      total+=entry.text.size();
      if(total>65536||entry.text.empty())return false;
      restored.push_back(std::move(entry));
    }
    entries=std::move(restored);
    return true;
  }catch(...){return false;}
}
}
}
