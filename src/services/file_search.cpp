// OLE DB query and row binding adapted from PixelPerch src/search/index.rs.
// MIT, Copyright (c) 2026 Rover1218. See docs/licenses/PixelPerch.txt.
#include "services/file_search.hpp"
#include <windows.h>
#include <oledb.h>
#include <msdasc.h>
#include <wrl/client.h>
#include <cstddef>

namespace ni {
namespace {
using Microsoft::WRL::ComPtr;
std::wstring expression(const std::wstring& input){
  std::wstring words,word;
  bool enough=false;
  auto flush=[&]{
    if(word.empty())return;
    if(word.size()>=2)enough=true;
    if(!words.empty())words+=L" AND ";
    words+=L"\""+word+L"*\"";
    word.clear();
  };
  if(input.size()>128)return {};
  for(auto c:input){
    if(IsCharAlphaNumericW(c))word+=c;
    else flush();
  }
  flush();
  return enough?words:L"";
}
struct Row { DBSTATUS status; wchar_t path[2048]; };
struct Access {
  ComPtr<IAccessor> owner;
  HACCESSOR handle{};
  ~Access(){if(handle)owner->ReleaseAccessor(handle,nullptr);}
};
struct Batch {
  IRowset* rows;
  DBCOUNTITEM count{};
  HROW* handles{};
  ~Batch(){
    if(handles){
      if(count)rows->ReleaseRows(count,handles,nullptr,nullptr,nullptr);
      CoTaskMemFree(handles);
    }
  }
};
}

std::optional<std::vector<std::wstring>> search_files(const std::wstring& query,std::stop_token stop){
  std::vector<std::wstring> paths;
  auto words=expression(query);
  if(words.empty()||stop.stop_requested())return paths;
  const auto sql=L"SELECT TOP 50 System.ItemPathDisplay FROM SystemIndex WHERE SCOPE='file:' AND CONTAINS(System.FileName,'"+
    words+L"') ORDER BY System.DateModified DESC";
  ComPtr<IDataInitialize> init;
  ComPtr<IDBInitialize> source;
  ComPtr<IDBCreateSession> sessions;
  ComPtr<IDBCreateCommand> commands;
  ComPtr<ICommandText> command;
  ComPtr<IRowset> rows;
  constexpr GUID dialect{0xc8b521fb,0x5cf3,0x11ce,{0xad,0xe5,0,0xaa,0,0x44,0x77,0x3d}};
  if(FAILED(CoCreateInstance(__uuidof(MSDAINITIALIZE),nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(init.GetAddressOf())))||
     FAILED(init->GetDataSource(nullptr,CLSCTX_INPROC_SERVER,
       L"provider=Search.CollatorDSO.1;EXTENDED PROPERTIES=\"Application=Windows\"",
       __uuidof(IDBInitialize),reinterpret_cast<IUnknown**>(source.GetAddressOf())))||
     FAILED(source->Initialize())||FAILED(source.As(&sessions))||
     FAILED(sessions->CreateSession(nullptr,__uuidof(IDBCreateCommand),reinterpret_cast<IUnknown**>(commands.GetAddressOf())))||
     FAILED(commands->CreateCommand(nullptr,__uuidof(ICommandText),reinterpret_cast<IUnknown**>(command.GetAddressOf())))||
     FAILED(command->SetCommandText(dialect,sql.c_str()))||stop.stop_requested()||
     FAILED(command->Execute(nullptr,__uuidof(IRowset),nullptr,nullptr,reinterpret_cast<IUnknown**>(rows.GetAddressOf())))||!rows)return {};
  Access access;
  DBBINDING bind{};
  bind.iOrdinal=1;
  bind.obStatus=offsetof(Row,status);
  bind.obValue=offsetof(Row,path);
  bind.dwPart=DBPART_STATUS|DBPART_VALUE;
  bind.dwMemOwner=DBMEMOWNER_CLIENTOWNED;
  bind.cbMaxLen=sizeof(Row::path);
  bind.wType=DBTYPE_WSTR;
  if(FAILED(rows.As(&access.owner))||
     access.owner->CreateAccessor(DBACCESSOR_ROWDATA,1,&bind,sizeof(Row),&access.handle,nullptr)!=S_OK)return {};
  while(!stop.stop_requested()){
    Batch batch{rows.Get()};
    if(FAILED(rows->GetNextRows(DB_NULL_HCHAPTER,0,10,&batch.count,&batch.handles)))return {};
    if(!batch.count)break;
    for(DBCOUNTITEM i=0;i<batch.count;++i){
      Row row{};
      if(FAILED(rows->GetData(batch.handles[i],access.handle,&row))||row.status!=DBSTATUS_S_OK)continue;
      row.path[2047]=0;
      if(IsCharAlphaW(row.path[0])&&row.path[1]==L':'&&row.path[2]==L'\\')
        paths.emplace_back(row.path);
    }
  }
  return paths;
}
}
