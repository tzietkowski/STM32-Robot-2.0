# STM32 development in VS Code on Windows

Use native VS Code, CMake 3.25 or newer, Ninja, Git, STM32 ARM GCC/G++ and GDB, and STM32CubeProgrammer. Install the official STM32CubeIDE extension pack, Microsoft C/C++, CMake Tools, Python and Python Debugger as needed. CMake Tools supplies CTest integration. STM32CubeMX remains the editor for the existing IOC. [ST installation and driver guide](https://dev.st.com/stm32cube-docs/stm32cubeide-vscode/latest/en/docs/markup/getting_started/installation.html)

Open the repository root in an ordinary Windows VS Code window. In PowerShell, use the actual VS Code path if Cursor also provides a `code` command.

```powershell
Set-Location (Join-Path $HOME 'Documents/Projects/STM32-Robot-2.0')
Get-Command code -All
$code = Join-Path $env:LOCALAPPDATA 'Programs\Microsoft VS Code\bin\code.cmd'
& $code .
```

On a new machine, run the following for missing extensions only. Use the actual path to VS Code for a system installation.

```powershell
& $code --list-extensions --show-versions
& $code --install-extension stmicroelectronics.stm32-vscode-extension
& $code --install-extension ms-vscode.cpptools
& $code --install-extension ms-vscode.cmake-tools
& $code --install-extension ms-python.python
& $code --install-extension ms-python.debugpy
```

Install MSYS2 from its official site if the UCRT64 compiler is missing. In the **MSYS2 UCRT64** terminal, complete the initial package update and install GCC and GDB. If the updater asks you to close the terminal, reopen it and repeat the update first. [MSYS2 installation](https://www.msys2.org/) · [UCRT64 toolchain packages](https://packages.msys2.org/groups/mingw-w64-ucrt-x86_64-toolchain)

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb
```

Set the host tool directory in the PowerShell process used to start VS Code. This machine uses a per-user MSYS2 installation under `%LOCALAPPDATA%/STM32RobotToolchains/msys64` and a user-level `ROBOT_UCRT64_BIN` variable. Close existing VS Code windows first so the new process inherits the variable. Use the bin directory of your actual install.

```powershell
$env:ROBOT_UCRT64_BIN = (Join-Path $env:LOCALAPPDATA 'STM32RobotToolchains/msys64/ucrt64/bin').Replace('\', '/')
& "$env:ROBOT_UCRT64_BIN/gcc.exe" --version
& "$env:ROBOT_UCRT64_BIN/g++.exe" --version
& "$env:ROBOT_UCRT64_BIN/gdb.exe" --version
Get-Command arm-none-eabi-gcc, arm-none-eabi-g++, arm-none-eabi-gdb, cmake, ninja, git
& $code .
```

## Codex in VS Code

1. Open the root with the Microsoft VS Code command above. On this machine plain code resolves to Cursor first.
2. In Extensions search for @id:openai.chatgpt and check the publisher OpenAI. [Codex in Marketplace](https://marketplace.visualstudio.com/items?itemName=openai.chatgpt) is recommended by this workspace. Codex Audio is a separate extension. Install only with approval.
3. Open the Codex panel, sign in with ChatGPT and start a local conversation. Request one hint about the selected test. Review the diff before accepting changes.
4. Select the host-debug configure preset for tests or stm32-debug for firmware and run CMake Configure to refresh IntelliSense. Running a task alone may leave a different preset active.

Use **Open Day 01 in STM32CubeMX** to inspect the IOC. Keep the CubeIDE generator and review USER CODE sections and the explicit firmware source list before any regeneration. The C++ app and LED driver are wired into CMake. Check CubeIDE include paths and sources separately before relying on its build.

## Build

In VS Code, select **CMake: Select Configure Preset**, choose `stm32-debug`, and run **CMake: Configure** and **CMake: Build**. Alternatively, use **Tasks: Run Task** and choose **Build stm32-debug**, or invoke the default build task with Ctrl+Shift+B. Use the Release preset to produce an optimized build. Each preset exports its own `compile_commands.json` in its build directory. C/C++ IntelliSense follows the active CMake configure preset.

```powershell
cmake --preset stm32-debug
cmake --build --preset stm32-debug
cmake --preset stm32-release
cmake --build --preset stm32-release
```

The ELF, HEX, BIN, and map are under `build/stm32-debug` or `build/stm32-release`. Use the VS Code Source Control view for Git status and diffs.

## Probe, flash and debug

Prepare the GNU tools, ST-LINK GDB Server, device data and STM32CubeProgrammer bundles in the official ST extension if it requests them. For the existing standalone Programmer installation, check probe detection with the list command.

```powershell
$programmer = Join-Path ${env:ProgramFiles} 'STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe'
& $programmer -l st-link
```

After programming is approved, connect the board and choose **STM32 Debug (programs flash)** in **Run and Debug**. Press F5. The launch uses the Debug ELF and stops at `main`. Use **Variables** and **Watch** for locals and pointer expressions such as `*ptr` when valid and in scope. Use the ST memory and register views for an address or peripheral, and the Debug Console for GDB commands such as `info registers`. [ST debug documentation](https://dev.st.com/stm32cube-docs/stm32cubeide-vscode/latest/en/docs/markup/development/debug.html)

For a standalone flash after approval, pass the ELF to CubeProgrammer over SWD and verify it.

```powershell
& $programmer -c port=SWD -w .\build\stm32-debug\day01_fundamentals.elf -v
if ($LASTEXITCODE -ne 0) { throw "CubeProgrammer failed with exit code $LASTEXITCODE" }
```

See [test setup](TESTING_GUIDE.md) and [verification results](ENVIRONMENT_VERIFICATION.md).
