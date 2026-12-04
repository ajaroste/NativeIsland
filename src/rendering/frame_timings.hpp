#pragma once
#include <chrono>

namespace ni {
struct FrameTimings {
  using Clock = std::chrono::steady_clock;
  bool animated{};
  double window{}, resize{}, data{}, pacing{}, wait{}, draw{}, present{}, commit{};
};

inline thread_local FrameTimings* frame_timings{};

class FrameSection {
public:
  explicit FrameSection(double FrameTimings::*field)
      : sample_(frame_timings), field_(field),
        start_(sample_ ? FrameTimings::Clock::now() : FrameTimings::Clock::time_point{}) {}
  ~FrameSection() {
    if(sample_) sample_->*field_ += std::chrono::duration<double, std::milli>(
      FrameTimings::Clock::now()-start_).count();
  }
private:
  FrameTimings* sample_;
  double FrameTimings::*field_;
  FrameTimings::Clock::time_point start_;
};
}
