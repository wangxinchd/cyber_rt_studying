#pragma once

#include <memory>
#include <string>

#include "cyber/class_loader/class_loader.h"
#include "cyber/component/component_wrapper.h"
#include "proto/class02.pb.h"

/*
  这个代码主要是展示劫持功能的实现，ComponentWrapper 通过继承 Component，并重写 Initialize
  方法，在其中创建了 NodeWrapper（带劫持功能）。GetNode 方法返回 NodeWrapper
  指针，确保劫持生效。这样，在 ComponentWrapper 中创建 Reader 时，会正确绑定到
  NodeWrapper::CreateReader，从而实现劫持功能。

*/

namespace apollo {
namespace cyber {
namespace examples {

using apollo::cyber::ComponentWrapper;
using apollo::cyber::Writer;
using apollo::cyber::examples::proto::SimpleLocalization;
using apollo::cyber::examples::proto::SimplePlanning;

class PlanningComponent : public ComponentWrapper<> {
public:
  bool Init() override;

private:
  std::shared_ptr<Writer<SimplePlanning>> planning_writer_;
  std::shared_ptr<Reader<SimpleLocalization>> localization_reader_;
  void OnLocalization(const std::shared_ptr<SimpleLocalization>& msg);

  uint64_t seq_ = 0;
  uint64_t recv_count_ = 0;
};
CYBER_REGISTER_COMPONENT(PlanningComponent)

} // namespace examples
} // namespace cyber
} // namespace apollo
