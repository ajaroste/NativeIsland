#pragma once
#include <functional>
#include <utility>

namespace ni {
// Owned and transitioned by the UI thread. Cleanup must be idempotent
// because a failed activation can have acquired resources.
class Module {
  enum class State { empty, stopped, running, suspended };
  State state_=State::empty;
  std::function<bool()> activate_;
  std::function<void()> release_;
  void cleanup() noexcept {
    try{release_();}catch(...){}
  }
public:
  Module()=default;
  Module(const Module&)=delete;
  Module& operator=(const Module&)=delete;
  ~Module(){Dispose();}
  void Initialize(std::function<bool()> activate,std::function<void()> release){
    Dispose();
    activate_=std::move(activate);
    release_=std::move(release);
    state_=State::stopped;
  }
  bool Start() noexcept {
    if(state_==State::running)return true;
    if(state_!=State::stopped)return false;
    try{
      if(activate_()){state_=State::running;return true;}
    }catch(...){}
    cleanup();
    return false;
  }
  void Suspend() noexcept {
    if(state_==State::running){cleanup();state_=State::suspended;}
  }
  bool Resume() noexcept {
    if(state_!=State::suspended)return state_==State::running;
    state_=State::stopped;
    return Start();
  }
  void Stop() noexcept {
    if(state_==State::running)cleanup();
    if(state_!=State::empty)state_=State::stopped;
  }
  void Dispose() noexcept {
    Stop();
    activate_=nullptr;
    release_=nullptr;
    state_=State::empty;
  }
  bool running()const noexcept{return state_==State::running;}
};
}
