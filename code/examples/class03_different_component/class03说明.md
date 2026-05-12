GDB 配置

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "g++ build and debug active file",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/install/bin/mainboard",
            "args": [
                "-d",
                "${workspaceFolder}/install/examples/class03_different_component/class01_empty_component/dag/class03_loc.dag",
            ],
            "stopAtEntry": false,
            "sourceFileMap": {
                "/proc/self/cwd": "${workspaceFolder}"
            },
            "cwd": "${workspaceFolder}",
            "environment": [
                {
                    "name": "GLOG_logtostderr",
                    "value": "1"
                },
                {
                    "name": "GLOG_v",
                    "value": "2"
                },
                {
                    "name": "GLOG_minloglevel",
                    "value": "0"
                },
                {
                    "name": "LD_LIBRARY_PATH",
                    "value": "${workspaceFolder}/install/lib:${workspaceFolder}/code/env/lib:"
                },
                {
                    "name": "CYBER_PATH",
                    "value": "${workspaceFolder}/install/examples/class03_different_component/class01_empty_component/"
                },
                {
                    "name": "CYBER_DOMAIN_ID",
                    "value": "0"
                }
            ],
            "externalConsole": false,
            "MIMode": "gdb",
            "setupCommands": [
                {
                    "text": "-gdb-set non-stop on"
                }
            ],
            "miDebuggerPath": "/usr/bin/gdb",
        }
    ]
}


```