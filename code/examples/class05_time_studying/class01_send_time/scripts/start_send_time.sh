#!/bin/bash

TOP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CYBER_RT_STUDYING_PATH=$(echo "$TOP_DIR" | sed 's|\(.*\)/install.*|\1|')

export GLOG_logtostderr=1
export GLOG_v=2
export GLOG_minloglevel=0

source ${CYBER_RT_STUDYING_PATH}/install/start_env.sh

sed -i "s|module_library : \".*\"|module_library : \"$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class01_send_time/lib/libclass05_class01_send_time.so\"|" \
"$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class01_send_time/dag/send_time.dag"

export CYBER_PATH=$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class01_send_time/

${CYBER_RT_STUDYING_PATH}/install/bin/mainboard -d "$CYBER_RT_STUDYING_PATH/install/examples/class05_time_studying/class01_send_time/dag/send_time.dag"
