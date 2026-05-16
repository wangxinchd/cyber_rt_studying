#ifndef EXAMPLES_CLASS05_SEND_TIME_COMPONENT_H_
#define EXAMPLES_CLASS05_SEND_TIME_COMPONENT_H_

#include <memory>
#include <string>

#include "cyber/class_loader/class_loader.h"
#include "cyber/component/component.h"
#include "cyber/component/timer_component.h"
#include "cyber/proto/clock.pb.h"

namespace apollo {
namespace cyber {
namespace examples {

using apollo::cyber::ComponentBase;
using apollo::cyber::TimerComponent;
using apollo::cyber::Writer;
using apollo::cyber::proto::Clock;

class SendTimeComponent : public TimerComponent {
 public:
  bool Init() override;
  bool Proc() override;

 private:
  std::shared_ptr<Writer<Clock>> clock_writer_;
  uint64_t seq_ = 0;
};
CYBER_REGISTER_COMPONENT(SendTimeComponent)

}  // namespace examples
}  // namespace cyber
}  // namespace apollo

#endif  // EXAMPLES_CLASS05_SEND_TIME_COMPONENT_H_
