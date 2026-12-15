#pragma once
#include "services/reminders.hpp"
#include <optional>
#include <sstream>
#include <algorithm>
#include <set>

namespace ni {
inline std::optional<Reminder> relative_reminder(std::wstring input,int64_t now){
  if(input.size()>2048)return {};
  std::wstring title,digits;
  if(input.ends_with(L" min")){
    auto pos=input.rfind(L" in ");
    if(pos==input.npos||pos+4>=input.size()-4)return {};
    title=input.substr(0,pos);
    digits=input.substr(pos+4,input.size()-pos-8);
  }else{
    for(auto unit:{L" dakika sonra ",L" dk sonra "}){
      auto pos=input.find(unit);
      if(pos==input.npos)continue;
      digits=input.substr(0,pos);
      title=input.substr(pos+wcslen(unit));break;
    }
  }
  if(title.find_first_not_of(L" \t")==title.npos||digits.empty()||digits.size()>5||
     digits.find_first_not_of(L"0123456789")!=digits.npos)return {};
  int minutes=std::stoi(digits);
  if(!minutes||minutes>10080)return {};
  Reminder result;
  result.title=title;result.start=now+minutes*60;result.end=result.start+3600;
  return result;
}

struct CalendarImport {
  std::vector<Reminder> events;
  size_t skipped{};
};
inline int64_t ics_date(const std::wstring& text,bool day){
  if(text.size()!=(day?8:16))return 0;
  for(size_t i=0;i<text.size();++i){
    if(i==8){if(text[i]!=L'T')return 0;}
    else if(i==15){if(text[i]!=L'Z')return 0;}
    else if(text[i]<L'0'||text[i]>L'9')return 0;
  }
  auto iso=text.substr(0,4)+L"-"+text.substr(4,2)+L"-"+text.substr(6,2);
  if(!day)iso+=L"T"+text.substr(9,2)+L":"+text.substr(11,2)+L":"+text.substr(13);
  return parse_calendar_time(iso,day);
}

// Explicit subset of RFC 5545. Never reinterpret floating or TZID dates as UTC.
inline CalendarImport parse_ics(const std::string& bytes){
  CalendarImport batch;
  if(bytes.empty()||bytes.size()>524288||bytes.find('\0')!=bytes.npos)return {};
  std::vector<std::string> lines;
  std::istringstream input(bytes);
  for(std::string line;std::getline(input,line);){
    if(line.ends_with('\r'))line.pop_back();
    if(line.empty())continue;
    if(!lines.empty()&&(line[0]==' '||line[0]=='\t'))lines.back()+=line.substr(1);
    else lines.push_back(std::move(line));
    if(lines.size()>20000||lines.back().size()>8192)return {};
  }
  if(lines.empty()||lines.back()!="END:VCALENDAR")return {};
  if(lines[0].starts_with("\xef\xbb\xbf"))lines[0].erase(0,3);
  if(lines.front()!="BEGIN:VCALENDAR")return {};
  bool active=false,skip=false,end_day=false;
  Reminder event;
  std::set<std::wstring> ids;
  for(const auto& line:lines){
    if(line=="BEGIN:VEVENT"){
      if(active)return {};
      active=true;skip=false;end_day=false;event={};continue;
    }
    if(!active)continue;
    if(line=="END:VEVENT"){
      active=false;
      if(skip||event.id.empty()||event.id.size()>256||event.title.empty()||event.title.size()>512||
         event.start<=0||event.end<=event.start||end_day!=event.all_day||
         event.end>253402300799LL||!ids.insert(event.id).second){++batch.skipped;continue;}
      event.calendar=L"ICS";
      batch.events.push_back(std::move(event));
      if(batch.events.size()>500)return {};
      continue;
    }
    auto sep=line.find(':');
    if(sep==line.npos)continue;
    auto key=line.substr(0,sep);
    auto raw=line.substr(sep+1);
    if(key=="UID")event.id=L"ics:"+std::wstring(winrt::to_hstring(raw));
    else if(key=="SUMMARY"){
      auto title=winrt::to_hstring(raw);
      bool escape=false;
      for(auto ch:title){
        if(!escape&&ch==L'\\'){escape=true;continue;}
        event.title+=escape&&(ch==L'n'||ch==L'N')?L' ':ch;
        escape=false;
      }
    }else if(key=="DTSTART"||key=="DTSTART;VALUE=DATE"){
      event.all_day=key!="DTSTART";
      event.start=ics_date(std::wstring(winrt::to_hstring(raw)),event.all_day);
    }else if(key=="DTEND"||key=="DTEND;VALUE=DATE"){
      end_day=key!="DTEND";
      event.end=ics_date(std::wstring(winrt::to_hstring(raw)),end_day);
    }else if(key=="RRULE"||key=="RDATE"||key.starts_with("RECURRENCE-ID")||line=="STATUS:CANCELLED")skip=true;
  }
  if(active)return {};
  return batch;
}
}
