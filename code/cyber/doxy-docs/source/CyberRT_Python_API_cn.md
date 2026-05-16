Python API 教程
=====================

## 1. 背景

Cyber RT 的核心功能使用 C++ 开发。我们也提供了更完善的 Python 接口，以帮助开发者为特定项目构建自己的工具。

## 2. Cyber RT Python 接口

Cyber RT 的 Python 接口是对相应 C++ 接口的封装。该实现不依赖其他第三方工具（如 swig），这使得维护更加简单。

## 3. Cyber RT 中的 Python 接口概述

目前，Python 接口覆盖了以下功能：

* 访问 channel 信息
* 服务端/客户端通信
* 查询 record 文件中的信息
* 读写 record 文件
* Time/Duration/Rate 相关操作
* 定时器

### 3.1 Channel 的读写

步骤如下：
  1. 首先创建一个 Node；
  2. 创建相应的 reader 或 writer；
  3. 如果要向 channel 写入数据，使用 writer 的 write 接口；
  4. 如果要从 channel 读取数据，使用 node 的 spin 接口，并在回调函数中处理消息。

接口说明如下：

```python
class Node:
    """
    Cyber Node 包装类。
    """

    def create_writer(self, name, data_type, qos_depth=1):
        """
        创建一个 topic writer，用于向 topic 发送消息。
        @param self
        @param name str: topic 名称
        @param data_type proto: 用于序列化的消息类
        """

   def create_reader(self, name, data_type, callback, args=None):
        """
        创建一个 topic reader，用于从 topic 接收消息。
        @param self
        @param name str: topic 名称
        @param data_type proto: 用于序列化的消息类
        @callback fn: 收到数据时调用的函数 (fn(data))。
                   如果设置了 args，函数必须接受 args 作为第二个参数，
                   即 fn(data, args)
        @args any: 传递给回调函数的额外参数
        """
	def create_client(self, name, request_data_type, response_data_type):
	"""
	"""
	def create_service(self, name, req_data_type, res_data_type, callback, args=None):

    def spin(self):
        """
        阻塞等待并处理消息。
        @param self
        """

class Writer(object):
    """
    Cyber Writer 包装类。
    """
    def write(self, data):
        """
        写入消息字符串。
        """
```

### 3.2 Record 接口

从 record 读取：

1. 创建一个 RecordReader；
2. 从 Record 中读取消息；

写入 record：

1. 创建一个 RecordWriter；
2. 将消息写入 record；

接口说明如下：

```python
class RecordReader(object):
    """
    Cyber RecordReader 包装类。
    """
    def read_messages(self, start_time=0, end_time=18446744073709551615):
        """
        从 bag 文件中读取消息。
        @param self
        @param start_time:
        @param end_time:
        @return: 生成器，返回 (message, data_type, timestamp) 元组
        """
	def get_messagenumber(self, channel_name):
        """
        返回消息数量。
        """
	def get_messagetype(self, channel_name):
        """
        返回消息类型。
        """
	def get_protodesc(self, channel_name):
        """
        返回消息的 proto 描述符。
        """
	def get_headerstring(self):
        """
        返回消息头字符串。
        """
	def reset(self):
        """
        重置。
        """
        return _CYBER_RECORD.PyRecordReader_Reset(self.record_reader)

    def get_channellist(self):
        """
        返回 channel 列表。
        """
        return _CYBER_RECORD.PyRecordReader_GetChannelList(self.record_reader)


class RecordWriter(object):
    """
    Cyber RecordWriter 包装类。
    """
	def open(self, path):
        """
        打开 record 文件用于写入。
        """
	def write_channel(self, channel_name, type_name, proto_desc):
        """
        按 channel 名称、类型名称和 proto 描述符写入 channel。
        """
	def write_message(self, channel_name, data, time, raw = True):
        """
        写入消息：channel 名称、数据、时间、是否为原始数据。
        """

	def set_size_fileseg(self, size_kilobytes):
        """
        设置文件分段大小。
        """

    def set_intervaltime_fileseg(self, time_sec):
        """
        设置文件时间间隔。
        """

    def get_messagenumber(self, channel_name):
        """
        返回消息数量。
        """

    def get_messagetype(self, channel_name):
        """
        返回消息类型。
        """

    def get_protodesc(self, channel_name):
        """
        返回消息的 proto 描述符。
        """

```

### 3.3 时间接口

```python
class Time(object):
	@staticmethod
    def now():
        time_now = Time(_CYBER_TIME.PyTime_now())
        return time_now

    @staticmethod
    def mono_time():
        mono_time = Time(_CYBER_TIME.PyTime_mono_time())
        return mono_time

    def to_sec(self):
        return _CYBER_TIME.PyTime_to_sec(self.time)

    def to_nsec(self):
        return _CYBER_TIME.PyTime_to_nsec(self.time)

    def sleep_until(self, nanoseconds):
        return _CYBER_TIME.PyTime_sleep_until(self.time, nanoseconds)
```

### 3.4 定时器接口

```python
class Timer(object):

    def set_option(self, period, callback, oneshot=0):
        """
        设置定时器选项。
        @param period 定时器的周期，单位为毫秒。
        @param callback 定时器需要执行的任务。
        @param oneshot 1: 仅在第一个定时周期后执行一次回调
                 0: 每个定时周期都执行回调
        """

    def start(self):

    def stop(self):

```

## 4. 示例

### 4.1 从 Channel 读取（位于 cyber/python/examples/listener.py）

```python
import sys
sys.path.append("../")
from cyber_py import cyber
from modules.common.util.testdata.simple_pb2 import SimpleMessage

def callback(data):

    """
    reader 消息回调函数。
    """
    print "="*80
    print "py:reader callback msg->:"
    print data
    print "="*80

def test_listener_class():
    """
    读取消息。
    """
    print "=" * 120
    test_node = cyber.Node("listener")
    test_node.create_reader("channel/chatter",
            SimpleMessage, callback)
    test_node.spin()

if __name__ == '__main__':

    cyber.init()
    test_listener_class()
    cyber.shutdown()


 ```

### 4.2 向 Channel 写入（位于 cyber/python/examples/talker.py）

 ```python
from modules.common.util.testdata.simple_pb2 import SimpleMessage
from cyber_py import cyber
"""模块用于 talker 示例。"""
import time
import sys
sys.path.append("../")

def test_talker_class():
    """
    测试 talker。
    """
    msg = SimpleMessage()
    msg.text = "talker:send Alex!"
    msg.integer = 0
    test_node = cyber.Node("node_name1")
    g_count = 1
    writer = test_node.create_writer("channel/chatter",
                                     SimpleMessage, 6)
    while not cyber.is_shutdown():
        time.sleep(1)
        g_count = g_count + 1
        msg.integer = g_count
        print "="*80
        print "write msg -> %s" % msg
        writer.write(msg)

if __name__ == '__main__':
    cyber.init()
    test_talker_class()
    cyber.shutdown()

```

### 4.3 读写 Record 文件（位于 cyber/python/examples/record.py）

```python
"""模块用于 record 示例。"""

import time
import sys

sys.path.append("../")
from cyber_py import cyber
from cyber_py import record
from google.protobuf.descriptor_pb2 import FileDescriptorProto
from modules.common.util.testdata.simple_pb2 import SimpleMessage

TEST_RECORD_FILE = "test02.record"
CHAN_1 = "channel/chatter"
CHAN_2 = "/test2"
MSG_TYPE = "apollo.common.util.test.SimpleMessage"
STR_10B = "1234567890"
TEST_FILE = "test.record"

def test_record_writer(writer_path):
    """
    record writer。
    """
    fwriter = record.RecordWriter()
    if not fwriter.open(writer_path):
        print "writer open failed!"
        return
    print "+++ begin to writer..."
    fwriter.write_channel(CHAN_1, MSG_TYPE, STR_10B)
    fwriter.write_message(CHAN_1, STR_10B, 1000)

    msg = SimpleMessage()
    msg.text = "AAAAAA"

    file_desc = msg.DESCRIPTOR.file
    proto = FileDescriptorProto()
    file_desc.CopyToProto(proto)
    proto.name = file_desc.name
    desc_str = proto.SerializeToString()

    fwriter.write_channel('chatter_a', msg.DESCRIPTOR.full_name, desc_str)
    fwriter.write_message('chatter_a', msg, 998, False)
    fwriter.write_message("chatter_a", msg.SerializeToString(), 999)

    fwriter.close()

def test_record_reader(reader_path):
    """
    record reader。
    """
    freader = record.RecordReader(reader_path)
    time.sleep(1)
    print "+"*80
    print "+++begin to read..."
    count = 1
    for channelname, msg, datatype, timestamp in freader.read_messages():
        print "="*80
        print "read [%d] msg" % count
        print "chnanel_name -> %s" % channelname
        print "msg -> %s" % msg
        print "msgtime -> %d" % timestamp
        print "msgnum -> %d" % freader.get_messagenumber(channelname)
        print "msgtype -> %s" % datatype
        count = count + 1

if __name__ == '__main__':
    cyber.init()
    test_record_writer(TEST_RECORD_FILE)
    test_record_reader(TEST_RECORD_FILE)
    cyber.shutdown()

```
