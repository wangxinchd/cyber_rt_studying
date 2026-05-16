#! /usr/bin/bash

# 启动环境

# /mnt/sd_data/git_project/sim_plan/sim_plan/cyber_rt_studying/code/env/lib

TOP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CYBER_RT_STUDYING_PATH=$(echo "$TOP_DIR" | sed 's|\(.*\)/install.*|\1|')

export LD_LIBRARY_PATH=${CYBER_RT_STUDYING_PATH}/code/env/lib:$LD_LIBRARY_PATH
export LD_LIBRARY_PATH=${CYBER_RT_STUDYING_PATH}/install/lib:$LD_LIBRARY_PATH

export PATH=/usr/lib/python3.6/bin:$PATH
export LD_LIBRARY_PATH=/usr/lib/python3.6/lib:$LD_LIBRARY_PATH
export PYTHONPATH=${CYBER_RT_STUDYING_PATH}/install/lib/python3.6/site-packages:$PYTHONPATH

export CYBER_PATH=/mnt/sd_data/git_project/sim_plan_all/02-sim_plan_0422/cyber_rt_studying/install/examples

# ldd ${CYBER_RT_STUDYING_PATH}/install/bin/mainboard