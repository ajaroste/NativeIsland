#pragma once
#include "media/lyrics.hpp"
#include <memory>
#include <chrono>
#include <algorithm>
#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <cstdint>

namespace ni {
struct MediaSnapshot {
  std::wstring title,artist,source;
  std::shared_ptr<const Lyrics> lyrics;
  bool playing{},available{},can_play{},can_previous{},can_next{},can_seek{};
  double position{},duration{},rate{1};
  std::chrono::steady_clock::time_point sampled{};
  double progress(bool reduced)const{
    if(reduced||!playing||duration<=0||sampled==std::chrono::steady_clock::time_point{})return position;
    double dt=std::chrono::duration<double>(std::chrono::steady_clock::now()-sampled).count();
    return std::clamp(position+std::clamp(dt,0.,1.25)*rate,0.,duration);
  }
  std::shared_ptr<const std::vector<std::uint8_t>> art_pixels;
  std::uint32_t art_color{};
  unsigned art_width{},art_height{};
  std::uint64_t art_version{};
};
class MediaService {
public:
  using Callback = std::function<void()>;
  ~MediaService();
  void start(Callback callback);
  void stop();
  MediaSnapshot snapshot() const;
  void cycle_player(){command_=Command::cycle;}
  void play_pause();
  void next();
  void previous();
  void seek(double seconds);
  void set_visible(bool value){visible_=value;}
private:
  enum class Command { none, cycle, play_pause, next, previous, seek };
  void run(std::stop_token stop);
  mutable std::mutex mutex_;
  MediaSnapshot snapshot_;
  Callback callback_;
  std::atomic<Command> command_{Command::none};
  std::atomic<double> seek_seconds_{};
  std::jthread worker_;
  std::atomic<bool> visible_{true};
};
}

