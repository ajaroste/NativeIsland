#pragma once
#include <windows.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Radios.h>

namespace ni {
// Invoked from the STA message loop. Every continuation returns to the
// originating apartment. The coroutine never retains a pointer to the island.
inline winrt::fire_and_forget change_radio(HWND owner,bool wifi){
  using namespace winrt::Windows::Devices::Radios;
  static bool active=false;
  if(active)co_return;
  active=true;
  struct Reset{bool& flag;~Reset(){flag=false;}} reset{active};
  auto title=wifi?L"Wi-Fi":L"Bluetooth";
  auto report=[=](const wchar_t* message){
    if(IsWindow(owner))MessageBoxW(owner,message,title,MB_ICONINFORMATION);
  };
  try{
    auto permission=co_await Radio::RequestAccessAsync();
    if(permission!=RadioAccessStatus::Allowed){
      report(L"Windows radyo denetimi izni vermedi.");co_return;
    }
    auto radios=co_await Radio::GetRadiosAsync();
    auto kind=wifi?RadioKind::WiFi:RadioKind::Bluetooth;
    Radio selected{nullptr};
    for(auto radio:radios){
      if(radio.Kind()!=kind)continue;
      if(selected){report(L"Birden fazla adaptör bulundu. Windows ayarlarından seçim yapın.");co_return;}
      selected=radio;
    }
    if(!selected){report(L"Desteklenen adaptör yok.");co_return;}
    auto state=selected.State();
    if(state!=RadioState::On&&state!=RadioState::Off){
      report(L"Donanım veya sistem ilkesi denetimi engelliyor.");co_return;
    }
    bool turn_on=state==RadioState::Off;
    auto prompt=turn_on?L"Radyo açılsın mı?":L"Radyo kapatılsın mı? Mevcut bağlantılar kesilebilir.";
    if(!IsWindow(owner)||MessageBoxW(owner,prompt,title,MB_YESNO|MB_DEFBUTTON2|MB_ICONQUESTION)!=IDYES||
       !IsWindow(owner)||state!=selected.State())co_return;
    auto target=turn_on?RadioState::On:RadioState::Off;
    auto result=co_await selected.SetStateAsync(target);
    if(result!=RadioAccessStatus::Allowed||selected.State()!=target)
      report(L"Durum değişikliği doğrulanamadı.");
    else report(turn_on?L"Açıldı.":L"Kapatıldı.");
  }catch(...){report(L"Windows radyo denetimi kullanılamıyor.");}
}
}
