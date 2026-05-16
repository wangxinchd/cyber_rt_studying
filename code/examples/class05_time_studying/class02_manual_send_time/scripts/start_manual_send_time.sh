#!/bin/bash

# Usage: ./start_manual_send_time.sh <time_in_ns>
# Example: ./start_manual_send_time.sh [开始时间] 持续帧数 [间隔周期] 是否连续发送


TOP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CYBER_RT_STUDYING_PATH=$(echo "$TOP_DIR" | sed 's|\(.*\)/install.*|\1|')

BIN_PATH="$(dirname "$TOP_DIR")/bin/manual_send_time"
export GLOG_logtostderr=1
export GLOG_v=2
export GLOG_minloglevel=0

export CYBER_PATH=$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class02_manual_send_time/
source ${CYBER_RT_STUDYING_PATH}/install/start_env.sh

if [ $# -lt 1 ]; then
    echo "Usage: $0 <time_in_ns> [duration_frames] [间隔周期] [continuous_send (1/0)]"
    echo "Example: $0 <1000000, 即1ms> <10000> <1/10 ms> <1>"
    exit 1
fi

export CYBER_PATH=$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class01_send_time/

echo "LD_LIBRARY_PATH: ${LD_LIBRARY_PATH}"

echo " ======== ${BIN_PATH} ======== "
"$BIN_PATH" "$1" "$2" "$3" "$4"
