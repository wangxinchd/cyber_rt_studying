#include "examples/class05_time_studying/class01_send_time/send_time_component.h"

#include "cyber/time/time.h"

namespace apollo {
namespace cyber {
namespace examples {

using apollo::cyber::Time;

bool SendTimeComponent::Init() {
  clock_writer_ = node_->CreateWriter<Clock>("/clock");
  AINFO << "SendTimeComponent Init ok";
  return true;
}

bool SendTimeComponent::Proc() {
  auto msg = std::make_shared<Clock>();
  msg->set_clock(seq_ * 100000000ULL);  // 0s, 100ms, 200ms, ...
  clock_writer_->Write(msg);

  AINFO << "SendTime sent seq=" << seq_ << " time="
        << (seq_ * 100000000ULL / 1000000000.0) << "s";
  seq_++;
  return true;
}

}  // namespace examples
}  // namespace cyber
}  // namespace apollo
