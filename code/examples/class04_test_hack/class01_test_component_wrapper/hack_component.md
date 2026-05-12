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
                "${workspaceFolder}/install/examples/class04_test_hack/class01_test_component_wrapper/dag/class01_test_component_wrapper.dag",
            ],
            "stopAtEntry": false,
            "sourceFileMap": {
                "/proc/self/cwd": "${workspaceFolder}"
            },
            "cwd": "${workspaceFolder}",
            "environment": [
                {
                    "name": "LD_LIBRARY_PATH",
                    "value": "${workspaceFolder}/install/lib:${workspaceFolder}/code/env/lib:"
                },
                {
                    "name": "CYBER_PATH",
                    "value": "${workspaceFolder}/install/examples/class01_test_mainboard/"
                }
            ],
            "externalConsole": false,
            "MIMode": "gdb",
            "setupCommands": [
                {
                    "text": "-enable-pretty-printing",
                },
            ],
            "miDebuggerPath": "/usr/bin/gdb",
        }
    ]
}
```