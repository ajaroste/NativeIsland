#include "core/diagnostics.hpp"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
  ni::diagnostic("logon-task-invoked");
  wchar_t path[32768]{};
  const DWORD length=GetModuleFileNameW(nullptr,path,static_cast<DWORD>(std::size(path)));
  if(!length||length>=std::size(path)){
    const DWORD error=GetLastError();
    ni::diagnostic("logon-launcher-path-error",error);
    return static_cast<int>(error);
  }
  const auto directory=std::filesystem::path(path).parent_path();
  const auto executable=directory/L"NativeIsland.exe";
  std::wstring command=L"\""+executable.wstring()+L"\" --windows-logon";
  STARTUPINFOW startup{sizeof(startup)};
  PROCESS_INFORMATION child{};
  if(!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,0,nullptr,
                     directory.c_str(),&startup,&child)){
    const DWORD error=GetLastError();
    ni::diagnostic("logon-launch-failed",error);
    return static_cast<int>(error);
  }
  CloseHandle(child.hThread);
  CloseHandle(child.hProcess);
  return 0;
}
