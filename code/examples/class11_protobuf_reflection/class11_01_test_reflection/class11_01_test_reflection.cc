#include <cstdio>
#include <iostream>
#include "proto/test.pb.h"
#include <google/protobuf/message.h>

using namespace std;

using google::protobuf::Message;
using google::protobuf::Reflection;
using google::protobuf::Descriptor;
using google::protobuf::FieldDescriptor;

int main(int argc, char *argv[]) {
  Test msg;

  msg.set_bar(42);
  msg.set_foo("I'm hiber");

  const Descriptor* msg_descriptor = msg.GetDescriptor();

  for (int i = 0; i < msg_descriptor->field_count(); ++i) {
    const FieldDescriptor* fd_descriptor = msg_descriptor->field(i);

    string name = fd_descriptor->name();
    printf("Field name: %s\n", name.c_str());
  }

  const Reflection* msg_reflection = msg.GetReflection();
  const FieldDescriptor* bar_field = msg_descriptor->FindFieldByName("bar");
  if (bar_field != nullptr) {
    int bar_val = msg_reflection->GetInt32(msg, bar_field);
    printf("Bar value: %d\n", bar_val);
  }

  const FieldDescriptor* foo_field = msg_descriptor->FindFieldByName("foo");
  if (foo_field != nullptr) {
    string foo_val = msg_reflection->GetString(msg, foo_field);
    printf("Foo value: %s\n", foo_val.c_str());
  }

  return 0;
}