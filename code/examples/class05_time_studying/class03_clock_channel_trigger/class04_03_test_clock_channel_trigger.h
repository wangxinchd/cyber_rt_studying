#pragma once

#include <memory>
#include <string>

#include "cyber/class_loader/class_loader.h"
#include "cyber/component/component.h"
#include "cyber/component/timer_component.h"
#include "proto/class03.pb.h"

namespace apollo {
namespace cyber {
namespace examples {

using apollo::cyber::examples::proto::TestClockChannelTrigger;
using apollo::cyber::Writer;
using apollo::cyber::Reader;

class TestClockChannelTrigger : public Component<> {
 public:
  bool Init() override;

 private:
  void OnClockChannelTrigger(const std::shared_ptr<TestClockChannelTrigger>& msg);

  std::shared_ptr<Reader<TestClockChannelTrigger>> clock_channel_trigger_reader_;
  uint64_t recv_count_ = 0;
  uint64_t seq_ = 0;
};
CYBER_REGISTER_COMPONENT(TestClockChannelTrigger)

}  // namespace examples
}  // namespace cyber
}  // namespace apollo
