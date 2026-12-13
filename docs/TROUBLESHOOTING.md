# Troubleshooting

| Symptom | Check or action |
| --- | --- |
| `code .` opens Cursor | Run `Get-Command code -All` and invoke the Microsoft VS Code `bin\code.cmd` directly. |
| CMake cannot identify host GCC or G++ | Check that `$env:ROBOT_UCRT64_BIN` points to MSYS2's `ucrt64/bin` and was set before starting VS Code. `Test-Path "$env:ROBOT_UCRT64_BIN/gcc.exe"` should return true. |
| A preset retained a previous compiler | Run `cmake --fresh --preset host-debug` or the corresponding ARM preset after correcting the tool path. |
| ARM compiler or Ninja missing | Run `Get-Command arm-none-eabi-gcc, arm-none-eabi-g++, ninja` and correct the current session's PATH. |
| Dependency download fails | Check access to GitHub and PyPI. Use local pinned sources with the documented FetchContent overrides or a local Python wheel directory with `python -m pip install --no-index --find-links <wheel-directory> -r tests/requirements.txt`. |
| Python resolves to a Windows Store alias | Use the path to the working native interpreter and create a local `.venv`. |
| CTest cases are missing in VS Code | Select the host preset, build, select the corresponding test preset, and refresh test discovery. |
| Python tests are missing | Select `.venv/Scripts/python.exe`, install the pinned requirements, then refresh Python test discovery. |
| ST-LINK list is empty | Use a known data cable and the board's ST-LINK USB connector. Check Windows Device Manager and repeat the read-only CubeProgrammer probe list. |
| ST debug profile cannot resolve tools | Check the official ST extension's bundles and device data. Verify the Debug ELF exists, then review the ST debug output. |
| Breakpoint or variable is unavailable | Use `stm32-debug` or `host-debug`, and inspect the variable while its stack frame is active. |

If Git reports dubious ownership, verify the workspace owner. For a known trusted local checkout, scope an exception to the one command with `git --no-optional-locks -c "safe.directory=$($PWD.Path)" status`.

For a driver prompt requiring elevation, request approval before installation. [ST driver setup](https://dev.st.com/stm32cube-docs/stm32cubeide-vscode/latest/en/docs/markup/getting_started/installation.html)
