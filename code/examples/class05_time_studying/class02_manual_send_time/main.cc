#include <iostream>
#include "cyber/cyber.h"
#include "cyber/init.h"
#include "cyber/proto/clock.pb.h"
#include "cyber/time/rate.h"

using apollo::cyber::Rate;


int main(int argc, char* argv[]) {
  // 打印输入参数
  std::cout << "Received arguments: ";
  for (int i = 1; i < argc; ++i) {
    std::cout << argv[i] << " ";
  }
  std::cout << std::endl;
  apollo::cyber::Init(argv[0]);
  auto node = apollo::cyber::CreateNode("manual_send_time");
  auto clock_writer = node->CreateWriter<apollo::cyber::proto::Clock>("/clock");
  
  if (argc < 2) {
    std::cout << "Usage: " << argv[0] << " <time_in_ns>" << std::endl;
    return 1;
  }
  
  int i = 0;
  uint64_t time_ns = std::stoull(argv[1]);
  int count = std::stoull(argv[2]);
  int interval = std::stoull(argv[3]);
  bool is_continuous = bool(std::stoull(argv[4]));

  if (is_continuous) {
    while (apollo::cyber::OK()) {
      auto msg = std::make_shared<apollo::cyber::proto::Clock>();
      msg->set_clock(time_ns);
      time_ns += interval * 1000000; // 加interval ms
      
      clock_writer->Write(msg);
      std::cout << "continuous: Sent clock: " << time_ns << " ns" << std::endl;
      std::this_thread::sleep_for(std::chrono::microseconds(interval)); // 1ms
      if (i >= count) {
        break;
      }
      i++;
    }
  } else {
    while (apollo::cyber::OK()) {
      if (i >= count) {
        break;
      }

      auto msg = std::make_shared<apollo::cyber::proto::Clock>();
      msg->set_clock(time_ns);
      clock_writer->Write(msg);

      std::cout << "no continuous: Sent clock: " << time_ns << " ns" << std::endl;
      std::this_thread::sleep_for(std::chrono::microseconds(interval)); // 5ms
      i++;
    }
  }

  

  return 0;
}
