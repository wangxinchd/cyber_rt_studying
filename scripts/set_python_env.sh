#!/bin/bash

# 判断是否有这个字段，只用判断键，不需要判断值，如果有则替换，如果没有则添加
BASHRC=~/.bashrc

cat >> ~/.bashrc <<'EOF'
export PATH=/usr/lib/python3.6/bin:$PATH
export LD_LIBRARY_PATH=/usr/lib/python3.6/lib:$LD_LIBRARY_PATH
export PYTHONPATH=~/.local/lib/python3.6/site-packages:$PYTHONPATH
EOF

source "$BASHRC"