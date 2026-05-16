#!/bin/bash

TOP_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CYBER_RT_STUDYING_PATH=$(echo "$TOP_DIR" | sed 's|\(.*\)/scripts.*|\1|')

is_container() {
    # 方法1：docker标志文件
    if [ -f /.dockerenv ]; then
        return 0
    fi

    # 方法2：cgroup检测
    if grep -qaE "docker|containerd|kubepods|lxc" /proc/1/cgroup; then
        return 0
    fi

    # 方法3：systemd虚拟化检测
    if command -v systemd-detect-virt >/dev/null 2>&1; then
        virt=$(systemd-detect-virt)
        if [ "$virt" != "none" ]; then
            return 0
        fi
    fi

    return 1
}

if is_container; then
    # echo "Detected container environment, installing Python 3.6..."

    cd ${CYBER_RT_STUDYING_PATH}/env_depend || exit 1

    # 判断是否已经下载并解压过Python 3.6.15
    if [ ! -f "Python-3.6.15.tgz" ]; then
        wget https://www.python.org/ftp/python/3.6.15/Python-3.6.15.tgz
        tar -xvf Python-3.6.15.tgz
    fi
    cd ${CYBER_RT_STUDYING_PATH}/env_depend/Python-3.6.15 || exit 1
    sudo ./configure --prefix=/usr/lib/python3.6 --enable-shared --with-pic

    sudo make -j$(nproc)
    sudo make altinstall
else
    echo "Not in container, skip Python 3.6 install"
fi


# /usr/lib/python3.6/bin/python3.6 -m pip install numpy
